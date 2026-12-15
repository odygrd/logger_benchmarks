// Setup of benchmark_iyengar_nanolog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "Iyengar_NanoLog/NanoLog.hpp"

#include <chrono>
#include <cstdio>
#include <thread>

void bench_setup()
{
  std::remove("iyengar_nanoLog_call_site_latency_percentile_linux_benchmark.log");

  // Iyengar NanoLog does not expose its worker thread handle. Pin this thread
  // before initialization so the worker inherits the backend CPU.
  set_thread_affinity(5);
  nanolog::initialize(nanolog::GuaranteedLogger(), "./",
                      "iyengar_nanoLog_call_site_latency_percentile_linux_benchmark.log", 10 * 1024 /* 10GB */);

  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement logs at INFO, below this level
  nanolog::set_log_level(nanolog::LogLevel::WARN);
#endif
}
