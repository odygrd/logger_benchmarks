# MSVC compile time, Quill f8d6097b

- Machine: odywin, Intel Core i5-12600K, Windows 11 Home 26H2 (build 26300.10075), Balanced power plan
- Compiler: MSVC 19.44.35217 for x64 (Visual Studio Community 2022 17.14.16, toolset 14.44.35207), CMake 3.31.6-msvc6, Ninja 1.12.1
- Configure: `cmake -S . -B build-ct -G Ninja -DCMAKE_BUILD_TYPE=Release -DQUILL_BUILD_BENCHMARKS=ON "-DCMAKE_CXX_FLAGS=/DWIN32 /D_WINDOWS /EHsc /GR /arch:AVX2"`
  (compile line: `/DWIN32 /D_WINDOWS /EHsc /GR /arch:AVX2 /O2 /Ob2 /DNDEBUG -std:c++20 -MD /bigobj /WX /W4 /EHsc`)
- Timed: only `cmake --build build-ct --target BENCHMARK_quill_compile_time -j 4`, three clean builds, the build
  directory deleted before each. No CPU affinity (Windows has no `taskset`); run after the runtime benchmarks
  had finished, with nothing else building.

| Build | Time |
|-------|------|
| 1 | 11.77 s |
| 2 | 11.83 s |
| 3 | 11.71 s |
| **Median** | **11.77 s** |

| File | Size |
|------|------|
| `BENCHMARK_quill_compile_time.exe` | 4,126,720 bytes = 4.13 MB |
| `compile_time_bench.cpp.obj` | 17,860,042 bytes = 17.86 MB |

Sizes were identical in all three builds. The currently published MSVC row reads 12.49 s, 4.62 MB and 21.88 MB.

## Traces

`msvc_compile_time_bench.cpp.json` (target `BENCHMARK_quill_compile_time`) and `msvc_recommended_usage.cpp.json`
(target `quill_example_recommended_usage`) were captured with `vcperf /start /noadmin /level3 quill` ...
`vcperf /stop /templates quill /timetrace <raw>` in a fresh build directory `build` inside the checkout (configured
as above plus `-DQUILL_BUILD_EXAMPLES=ON`), converted with `scripts/convert_vcperf_trace.py`, and the checkout path
replaced with `C:\path\to\quill` (the build directory then reads `C:\path\to\quill\build`). Compiler and Windows SDK
paths are kept. The raw vcperf output was deleted. A search for `odygr`, `Users` and `release-bench` finds
nothing. `scratch` matches once per file, only in Quill's own symbol
`?_release_scratch_state@BackendWorker@detail@v14@quill@@AEAAXXZ`, not in a path.
