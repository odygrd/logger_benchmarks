// Setup of benchmark_lwlog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"
#include "../lwlog_logger.h"

#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

namespace
{
std::unique_ptr<LwlogLogger> g_logger;
} // namespace

LwlogLogger* bench_setup()
{
  std::remove("lwlog_call_site_latency_percentile_linux_benchmark.log");

  g_logger = std::make_unique<LwlogLogger>("bench_logger", "./lwlog_call_site_latency_percentile_linux_benchmark.log");
  // The time and the thread id are the backend's: lwlog reads both when it writes the message
  g_logger->set_pattern("%T.%E [%t] %$:%# %l     %n - %v");

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level. lwlog's filter is a set of levels
  g_logger->set_level_filter(lwlog::level::info | lwlog::level::warning | lwlog::level::error | lwlog::level::critical);
#endif

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));
  pin_other_threads_on_windows(5);

  return g_logger.get();
}

// Waits until the backend has written every message
void bench_teardown() { g_logger.reset(); }
