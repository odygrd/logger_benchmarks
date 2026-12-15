// Setup of benchmark_xtr_call_site_latency.cpp, see CMakeLists.txt
// The same definitions as benchmark_xtr_call_site_latency.cpp: they change fmt's and XTR's code
#define FMT_HEADER_ONLY
#define XTR_USE_IO_URING 0

#include "../bench_platform.h"

#include "xtr/logger.hpp"

#include <chrono>
#include <cstdio>
#include <optional>
#include <thread>

namespace
{
std::optional<xtr::logger> g_logger;
} // namespace

xtr::logger* bench_setup()
{
  std::remove("xtr_call_site_latency_percentile_linux_benchmark.log");

  g_logger.emplace("xtr_call_site_latency_percentile_linux_benchmark.log");

  set_pthread_affinity(g_logger->consumer_thread_native_handle(), 5);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

  return &*g_logger;
}

void bench_teardown() { g_logger.reset(); }
