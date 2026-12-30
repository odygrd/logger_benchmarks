#!/usr/bin/env python3
"""
Runs every benchmark binary of a build and writes one bench_results_run<P>_<N>.txt per binary and
pass, for tools/generate_tables.py.

- Each pass runs the binaries in a random order, from a seed recorded in every results file, so
  no library always runs first or right after another library's large log file.
- Dirty pages are written back (os.sync) between binaries, so one benchmark's log file is not
  written to disk during the next benchmark.
- Every results file starts with the system configuration and ends with a delivery check: the
  lines of each text log the benchmark wrote, against the lines it should have written. The size of
  each log file comes last, measured after the benchmark has ended and closed it. The log files are
  deleted afterwards.
"""

from __future__ import annotations

import argparse
import os
import platform
import random
import re
import subprocess
import time
from pathlib import Path


def repo_root() -> Path:
    return Path(__file__).resolve().parents[1]


IS_WINDOWS = os.name == "nt"

# Libraries that are not built on Windows, see the Windows section in README.md
WINDOWS_EXCLUDED_LIBRARIES = ["xtr", "platformlab", "nanolog_backend", "iyengar", "reckless"]

# Files in the run directory that are never benchmark logs
NOT_LOGS = re.compile(r"^bench_results_.*\.txt$|^run-all.*\.log$|^build.*\.log$")


def find_benchmarks(build_dir: Path, synchronous: bool, scenarios: list[str] | None,
                    include_huge_pages: bool) -> list[Path]:
    suffix = ".exe" if IS_WINDOWS else ""
    latency_dir, throughput_dir = (("call_site_latency_sync", "throughput_sync") if synchronous
                                   else ("call_site_latency", "backend_total_time"))
    call_site = sorted((build_dir / "benchmarks" / latency_dir).glob(f"benchmark_*_call_site_latency_*{suffix}"))
    throughput = sorted((build_dir / "benchmarks" / throughput_dir).glob(f"BENCHMARK_*_{throughput_dir}*{suffix}"))

    paths = [path for path in call_site + throughput if path.is_file() and os.access(path, os.X_OK)]

    if not include_huge_pages:
        paths = [path for path in paths if "huge_pages" not in path.name]

    if scenarios:
        def scenario_of(path: Path) -> str:
            if path.name.startswith("BENCHMARK_"):
                return "throughput"
            # benchmark_<library>_call_site_latency_disabled_argument is a disabled scenario too
            stem = path.stem[: -len("_argument")] if path.stem.endswith("_disabled_argument") else path.stem
            return stem.rsplit("_", 1)[-1]

        paths = [path for path in paths if scenario_of(path) in scenarios]

    return paths


def parse_cpu_list(text: str) -> list[int]:
    """
    The CPUs of a list such as 8-11 or 0,2,4,6
    """
    cpus = []
    for part in text.split(","):
        first, _, last = part.partition("-")
        cpus += range(int(first), int(last or first) + 1)
    return cpus


def benchmark_command(bench: Path, producer_cpus: list[int] | None) -> list[str]:
    if IS_WINDOWS:
        return [str(bench)]

    # The benchmarks pin their own threads. This places the ones that a library starts before main() and the
    # benchmark cannot pin, such as the thread that writes PlatformLab NanoLog's file
    cpus = ",".join(map(str, producer_cpus)) if producer_cpus else "1-5"
    return ["taskset", "-c", cpus, str(bench)]


def numa_node(cpu: int) -> str:
    nodes = [path.name for path in Path(f"/sys/devices/system/cpu/cpu{cpu}").glob("node*")]
    return nodes[0] if nodes else "unavailable"


def read_text(path: str) -> str:
    try:
        return Path(path).read_text(encoding="utf-8").strip()
    except OSError:
        return "unavailable"


def system_fingerprint(producer_cpus: list[int] | None, backend_cpu: int | None) -> str:
    lines = [f"platform: {platform.platform()}", f"python: {platform.python_version()}"]

    if producer_cpus:
        lines.append("producer cpus: " + ", ".join(f"{cpu} ({numa_node(cpu)})" for cpu in producer_cpus))
        lines.append(f"backend cpu: {backend_cpu} ({numa_node(backend_cpu)})")

    if IS_WINDOWS:
        lines.append(f"processor: {platform.processor()}")
        return "\n".join(lines)

    cpu_model = "unavailable"
    for line in read_text("/proc/cpuinfo").splitlines():
        if line.startswith("model name"):
            cpu_model = line.split(":", 1)[1].strip()
            break
    else:
        # AArch64 has no model name there, lscpu looks it up from the CPU part number
        for line in subprocess.run(["lscpu"], capture_output=True, text=True).stdout.splitlines():
            if line.startswith("Model name"):
                cpu_model = line.split(":", 1)[1].strip()
                break

    cpu = producer_cpus[0] if producer_cpus else 1
    lines += [
        f"kernel: {platform.release()}",
        f"cpu: {cpu_model}",
        f"cmdline: {read_text('/proc/cmdline')}",
        f"governor cpu{cpu}: {read_text(f'/sys/devices/system/cpu/cpu{cpu}/cpufreq/scaling_governor')}",
        f"no_turbo: {read_text('/sys/devices/system/cpu/intel_pstate/no_turbo')}",
        f"numa_balancing: {read_text('/proc/sys/kernel/numa_balancing')}",
        f"transparent_hugepage: {read_text('/sys/kernel/mm/transparent_hugepage/enabled')}",
    ]

    idle_states = []
    for state in sorted(Path(f"/sys/devices/system/cpu/cpu{cpu}/cpuidle").glob("state*")):
        name = read_text(str(state / "name"))
        disabled = read_text(str(state / "disable"))
        idle_states.append(f"{name}={'off' if disabled == '1' else 'on'}")
    lines.append(f"cpuidle cpu{cpu}: {' '.join(idle_states) or 'unavailable'}")

    return "\n".join(lines)


def tracked_files(run_dir: Path) -> set[str]:
    """
    The files git tracks in the run directory, which are never benchmark logs: editing README.md during
    a run must not make it count as a log and be deleted
    """
    try:
        output = subprocess.run(["git", "ls-files"], cwd=run_dir, capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError):
        return set()
    return {line for line in output.splitlines() if "/" not in line}


TRACKED_FILES: set[str] = set()


def run_dir_files(run_dir: Path) -> dict[Path, float]:
    files = {}
    for path in run_dir.iterdir():
        if path.is_file() and not NOT_LOGS.match(path.name) and path.name not in TRACKED_FILES \
                and not path.name.startswith("."):
            files[path] = path.stat().st_mtime
    return files


def is_text_file(path: Path) -> bool:
    with path.open("rb") as file:
        head = file.read(4096)
    return b"\0" not in head


def count_lines(path: Path) -> int:
    count = 0
    with path.open("rb") as file:
        while chunk := file.read(1 << 20):
            count += chunk.count(b"\n")
    return count


def expected_lines(output: str) -> tuple[int, str]:
    """
    The lines a benchmark must have written: exact for throughput, a minimum for latency, which
    also writes a few warm-up lines
    """
    match = re.search(r"expected log lines: (\d+)", output)
    if match:
        return int(match.group(1)), "=="

    total = sum(int(value) for value in re.findall(r"Total messages (\d+)", output))
    return total, ">="


def delivery_check(output: str, written: list[Path]) -> list[str]:
    if "Scenario: disabled" in output:
        return ["delivery: not checked, disabled statements write nothing"]

    expected, relation = expected_lines(output)
    report = []

    for path in sorted(written):
        if not is_text_file(path):
            report.append(f"delivery: {path.name} binary, not checked")
            continue

        lines = count_lines(path)
        ok = lines == expected if relation == "==" else lines >= expected
        report.append(f"delivery: {path.name} lines {lines}, expected {relation} {expected}: {'OK' if ok else 'FAIL'}")

    if not written:
        report.append("delivery: no log file found")

    return report


def main() -> int:
    parser = argparse.ArgumentParser(description="Run every benchmark binary of a build.")
    parser.add_argument("--build-dir", type=Path, default=repo_root() / "cmake-build-release")
    parser.add_argument("--passes", type=int, default=5, help="number of passes over all binaries")
    parser.add_argument("--first-pass", type=int, default=1, help="number of the first pass, to resume a run")
    parser.add_argument("--seed", type=int, default=None, help="seed of the run order, random by default")
    parser.add_argument("--sync", action="store_true",
                        help="run the benchmarks of synchronous logging instead of the asynchronous ones")
    parser.add_argument("--scenarios", nargs="*", default=None,
                        help="only these scenarios: burst single cold disabled throughput")
    parser.add_argument("--include-huge-pages", action="store_true", help="also run the Quill huge pages variants")
    parser.add_argument("--only", default=None,
                        help="only the binaries whose name matches this regular expression, to rerun some of them")
    parser.add_argument("--tag", default="",
                        help="added to the results file names, so a rerun does not overwrite earlier results")
    parser.add_argument("--keep-logs", action="store_true", help="keep the log files the benchmarks write")
    parser.add_argument("--producer-cpus", type=parse_cpu_list, default=None,
                        help="the CPUs of the four caller threads, such as 8-11 or 0,2,4,6 (default: 1-4)")
    parser.add_argument("--backend-cpu", type=int, default=None, help="the CPU of the backend thread (default: 5)")
    args = parser.parse_args()

    # The benchmarks pin their own threads, see bench_cpu() in benchmarks/bench_platform.h
    environment = dict(os.environ)
    if args.producer_cpus is not None or args.backend_cpu is not None:
        if args.producer_cpus is None or args.backend_cpu is None:
            parser.error("--producer-cpus and --backend-cpu go together")
        if len(set(args.producer_cpus + [args.backend_cpu])) != 5 or len(args.producer_cpus) != 4:
            parser.error("--producer-cpus needs four CPUs, without the one of --backend-cpu")
        if IS_WINDOWS and max(args.producer_cpus + [args.backend_cpu]) > 63:
            parser.error("Windows can pin only to CPUs 0 to 63, its first processor group")

        environment["BENCH_CPUS"] = ",".join(map(str, args.producer_cpus + [args.backend_cpu]))

    benchmarks = find_benchmarks(args.build_dir, args.sync, args.scenarios, args.include_huge_pages)
    if args.only:
        benchmarks = [bench for bench in benchmarks if re.search(args.only, bench.name)]
    if IS_WINDOWS:
        benchmarks = [bench for bench in benchmarks
                      if not any(library in bench.name for library in WINDOWS_EXCLUDED_LIBRARIES)]
    if not benchmarks:
        raise SystemExit(f"No benchmark binaries found in {args.build_dir}")

    seed = args.seed if args.seed is not None else random.SystemRandom().randrange(1 << 32)
    print(f"Running {len(benchmarks)} benchmarks, {args.passes} passes, seed {seed}")

    # Run the benchmarks with high priority on Windows
    creation_flags = subprocess.HIGH_PRIORITY_CLASS if IS_WINDOWS else 0
    fingerprint = system_fingerprint(args.producer_cpus, args.backend_cpu)
    run_dir = repo_root()
    TRACKED_FILES.update(tracked_files(run_dir))
    tag = ("sync_" if args.sync else "") + args.tag

    for pass_number in range(args.first_pass, args.first_pass + args.passes):
        order = list(benchmarks)
        random.Random(seed + pass_number).shuffle(order)

        for index, bench in enumerate(order):
            output_path = run_dir / f"bench_results_run{pass_number}_{tag}{index}.txt"
            print(f"[pass {pass_number} {index + 1}/{len(order)}] {bench.name}")

            if hasattr(os, "sync"):
                os.sync()
            before = run_dir_files(run_dir)
            start = time.time()

            result = subprocess.run(benchmark_command(bench, args.producer_cpus), cwd=run_dir, env=environment,
                                    capture_output=True, text=True, creationflags=creation_flags)

            after = run_dir_files(run_dir)
            written = [path for path, mtime in after.items() if path not in before or mtime > before[path]]
            report = delivery_check(result.stdout, written)

            with output_path.open("w", encoding="utf-8") as output:
                output.write(f"bench: {bench}\n")
                output.write(f"pass: {pass_number}\nseed: {seed}\nposition: {index}\n")
                output.write(f"{fingerprint}\n\n")
                output.write(result.stdout)
                if result.stderr:
                    output.write(f"\nstderr:\n{result.stderr}\n")
                output.write(f"\nexit code: {result.returncode}\nwall time: {time.time() - start:.1f} s\n")
                output.write("\n".join(report) + "\n")
                for path in sorted(written):
                    output.write(f"log file: {path.name} {path.stat().st_size} bytes\n")

            for line in report:
                if line.endswith("FAIL"):
                    print(f"  {line}")
            if result.returncode != 0:
                print(f"  exit code {result.returncode}")

            if not args.keep_logs:
                for path in written:
                    path.unlink(missing_ok=True)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
