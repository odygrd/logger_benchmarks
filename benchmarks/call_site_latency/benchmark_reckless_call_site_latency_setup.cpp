// Setup of benchmark_reckless_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "reckless/file_writer.hpp"
#include "reckless/severity_log.hpp"

#include <chrono>
#include <cstdio>
#include <optional>
#include <thread>

using log_t = reckless::severity_log<reckless::indent<4>, ' ', reckless::severity_field, reckless::timestamp_field>;

namespace
{
std::optional<reckless::file_writer> g_writer;
std::optional<log_t> g_log;
} // namespace

log_t& bench_setup()
{
  std::remove("reckless_call_site_latency_percentile_linux_benchmark.log");

  g_writer.emplace("reckless_call_site_latency_percentile_linux_benchmark.log");
  // Reckless's default buffer sizes
  g_log.emplace(&*g_writer);
  g_log->permanent_error_policy(reckless::error_policy::block);
  g_log->temporary_error_policy(reckless::error_policy::block);

  set_pthread_affinity(g_log->worker_thread().native_handle(), 5);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

  return *g_log;
}

void bench_teardown()
{
  g_log.reset();
  g_writer.reset();
}
