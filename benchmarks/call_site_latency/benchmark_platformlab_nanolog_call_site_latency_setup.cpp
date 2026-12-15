// Setup of benchmark_platformlab_nanolog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "platformlab_nanolog/runtime/NanoLog.h"

#include <chrono>
#include <cstdio>
#include <thread>

void bench_setup()
{
  std::remove("platformlab_nanolog_call_site_latency_percentile_linux_benchmark.log");

  // setLogFile restarts NanoLog's worker. Pin this thread first so the new
  // worker inherits the backend CPU.
  set_thread_affinity(5);
  NanoLog::setLogFile("platformlab_nanolog_call_site_latency_percentile_linux_benchmark.log");

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level
  NanoLog::setLogLevel(NanoLog::NOTICE);
#endif
}
