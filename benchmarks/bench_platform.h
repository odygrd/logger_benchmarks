#pragma once

#include <cstddef>
#include <cstdlib>
#include <sstream>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#if defined(_WIN32)
  #ifndef NOMINMAX
    #define NOMINMAX
  #endif
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #include <windows.h>

  #include <tlhelp32.h>

  #include <algorithm>
#else
  #include <cerrno>
  #include <filesystem>
  #include <pthread.h>
  #include <sched.h>
  #include <unistd.h>
#endif

/**
 * Maps the CPU numbers used by the benchmarks (1-4 = caller threads, 5 = backend thread) to an OS
 * logical processor. The main thread uses CPU 1.
 *
 * The environment variable BENCH_CPUS replaces the mapping with five other CPUs in that order, such
 * as 8,9,10,11,24 to put the backend on another NUMA node. tools/run_all.py sets it from
 * --producer-cpus and --backend-cpu.
 *
 * Without it, this is the identity mapping on Linux.
 *
 * On Windows each benchmark CPU maps to the first logical processor of a distinct physical core,
 * preferring the highest performance efficiency class (P-cores on hybrid CPUs), so the benchmark
 * threads never share an SMT sibling or land on an E-core.
 */
inline size_t bench_cpu(size_t cpu)
{
  static std::vector<size_t> const chosen_cpus = []()
  {
    std::string value;
#if defined(_MSC_VER)
    // MSVC warns about std::getenv()
    char buffer[256]{};
    size_t size{0};
    (void)::getenv_s(&size, buffer, sizeof(buffer), "BENCH_CPUS");
    value = buffer;
#else
    char const* const variable = std::getenv("BENCH_CPUS");
    if (variable)
    {
      value = variable;
    }
#endif

    std::vector<size_t> result;
    std::istringstream list{value};
    for (std::string item; std::getline(list, item, ',');)
    {
      result.push_back(std::stoul(item));
    }
    return result;
  }();

  if (!chosen_cpus.empty())
  {
    return chosen_cpus.at(cpu - 1);
  }

#if defined(_WIN32)
  static std::vector<size_t> const cpu_map = []()
  {
    struct Core
    {
      int efficiency_class;
      size_t first_logical_cpu;
    };

    std::vector<Core> cores;

    DWORD length = 0;
    GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &length);
    std::vector<char> buffer(length);

    if (GetLogicalProcessorInformationEx(
          RelationProcessorCore, reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data()), &length))
    {
      for (char* ptr = buffer.data(); ptr < buffer.data() + length;)
      {
        auto const* info = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(ptr);

        // Only processor group 0 is used, as SetThreadAffinityMask works on the current group
        if ((info->Processor.GroupMask[0].Group == 0) && (info->Processor.GroupMask[0].Mask != 0))
        {
          unsigned long first_bit = 0;
          _BitScanForward64(&first_bit, info->Processor.GroupMask[0].Mask);
          cores.push_back(Core{info->Processor.EfficiencyClass, static_cast<size_t>(first_bit)});
        }

        ptr += info->Size;
      }
    }

    std::stable_sort(cores.begin(), cores.end(), [](Core const& lhs, Core const& rhs)
                     { return lhs.efficiency_class > rhs.efficiency_class; });

    std::vector<size_t> result;
    for (Core const& core : cores)
    {
      result.push_back(core.first_logical_cpu);
    }
    return result;
  }();

  return cpu < cpu_map.size() ? cpu_map[cpu] : cpu;
#else
  return cpu;
#endif
}

/**
 * Pins the calling thread to the given benchmark CPU
 */
inline void set_thread_affinity(size_t cpu_num)
{
#if defined(_WIN32)
  if (SetThreadAffinityMask(GetCurrentThread(), DWORD_PTR{1} << bench_cpu(cpu_num)) == 0)
  {
    throw std::system_error(static_cast<int>(GetLastError()), std::system_category());
  }
#else
  // Set this thread affinity
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  CPU_SET(bench_cpu(cpu_num), &cpuset);

  auto const err = sched_setaffinity(0, sizeof(cpuset), &cpuset);

  if (err == -1)
  {
    throw std::system_error(errno, std::system_category());
  }
#endif
}

/**
 * Pins another thread to the given benchmark CPU, aborts on failure
 */
inline void set_pthread_affinity(std::thread::native_handle_type thread, int cpu)
{
#if defined(_WIN32)
  if (SetThreadAffinityMask(static_cast<HANDLE>(thread), DWORD_PTR{1} << bench_cpu(static_cast<size_t>(cpu))) == 0)
    abort();
#else
  cpu_set_t cpus;
  CPU_ZERO(&cpus);
  CPU_SET(bench_cpu(static_cast<size_t>(cpu)), &cpus);
  if (::pthread_setaffinity_np(thread, sizeof(cpus), &cpus) != 0)
    abort();
#endif
}

/**
 * Some loggers do not expose their worker thread. This pins every thread of the process except the
 * calling thread to the given benchmark CPU. It must be called after the logger is initialised and
 * before any caller thread is started.
 *
 * The logger is created on a caller's CPU, as in an application, so the memory it allocates is on
 * the callers' NUMA node.
 */
inline void pin_other_threads(size_t cpu_num)
{
#if defined(_WIN32)
  DWORD const process_id = GetCurrentProcessId();
  DWORD const current_thread_id = GetCurrentThreadId();

  HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snapshot == INVALID_HANDLE_VALUE)
  {
    abort();
  }

  THREADENTRY32 entry{};
  entry.dwSize = sizeof(entry);
  if (Thread32First(snapshot, &entry))
  {
    do
    {
      if ((entry.th32OwnerProcessID != process_id) || (entry.th32ThreadID == current_thread_id))
      {
        continue;
      }

      HANDLE thread = OpenThread(THREAD_SET_INFORMATION | THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID);
      if (thread == nullptr)
      {
        // the thread exited after the snapshot was taken
        continue;
      }

      if (SetThreadAffinityMask(thread, DWORD_PTR{1} << bench_cpu(cpu_num)) == 0)
      {
        abort();
      }

      CloseHandle(thread);
    } while (Thread32Next(snapshot, &entry));
  }

  CloseHandle(snapshot);
#else
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  CPU_SET(bench_cpu(cpu_num), &cpuset);

  for (auto const& task : std::filesystem::directory_iterator{"/proc/self/task"})
  {
    pid_t const thread_id = std::stoi(task.path().filename().string());
    if (thread_id == ::gettid())
    {
      continue;
    }

    // ESRCH: the thread exited after it was listed
    if ((sched_setaffinity(thread_id, sizeof(cpuset), &cpuset) != 0) && (errno != ESRCH))
    {
      abort();
    }
  }
#endif
}
