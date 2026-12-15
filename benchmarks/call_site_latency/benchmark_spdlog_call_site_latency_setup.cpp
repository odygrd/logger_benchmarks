// Setup of benchmark_spdlog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "spdlog/async.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/spdlog.h"

#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

std::shared_ptr<spdlog::async_logger> bench_setup()
{
  std::remove("spdlog_call_site_latency_percentile_linux_benchmark.log");

  // Setup
  spdlog::set_automatic_registration(false);

  auto on_backend_start = []()
  {
    // Pin the spdlog backend thread away from the producers.
    set_thread_affinity(5);
  };

  // The default queue size and one worker thread, as spdlog::init_thread_pool() uses
  spdlog::init_thread_pool(spdlog::details::default_async_q_size, 1, on_backend_start);

  auto sink = std::make_shared<spdlog::sinks::basic_file_sink_st>(
    "spdlog_call_site_latency_percentile_linux_benchmark.log");
  auto logger = std::make_shared<spdlog::async_logger>("bench_logger", sink, spdlog::thread_pool(),
                                                       spdlog::async_overflow_policy::block);
  logger->set_pattern("%T.%F [%t] %s:%# %l     %n - %v");

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level
  logger->set_level(spdlog::level::info);
#endif

  return logger;
}
