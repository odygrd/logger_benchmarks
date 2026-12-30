// Setup of ../call_site_latency/benchmark_lwlog_call_site_latency.cpp with a synchronous logger
#include "../lwlog_logger.h"

#include <cstdio>
#include <memory>

namespace
{
std::unique_ptr<LwlogLogger> g_logger;
} // namespace

LwlogLogger* bench_setup()
{
  // The logger appends to an existing file
  std::remove("benchmark_lwlog_sync_call_site_latency.log");

  // By default lwlog flushes the file after every message
  g_logger =
    std::make_unique<LwlogLogger>("bench_logger", "./benchmark_lwlog_sync_call_site_latency.log");
  g_logger->set_pattern("%T.%E [%t] %$:%# %l %v");

  return g_logger.get();
}

void bench_teardown() { g_logger.reset(); }
