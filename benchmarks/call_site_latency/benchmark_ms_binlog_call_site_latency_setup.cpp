// Setup of benchmark_ms_binlog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "binlog/Session.hpp"
#include "binlog/Severity.hpp"
#include "binlog/default_session.hpp"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <thread>

namespace
{
std::atomic<bool> g_backend_done{false};
std::thread g_backend;
} // namespace

void bench_setup()
{
  std::remove("binlog_call_site_latency_percentile_linux_benchmark.blog");

  // Start a binlog backend logging threads to consume the logs
  g_backend = std::thread([]() {
    std::ofstream logfile("binlog_call_site_latency_percentile_linux_benchmark.blog", std::ofstream::out | std::ofstream::binary);

    // pin to cpu
    set_thread_affinity(5);

    // g_backend_done is read before consuming, so once it is set one more consume writes every
    // record logged before it
    while (true)
    {
      bool const finished = g_backend_done.load(std::memory_order_acquire);
      binlog::Session::ConsumeResult const consume_result = binlog::consume(logfile);
      if (finished && consume_result.bytesConsumed == 0)
      {
        break;
      }
    }
  });

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level
  binlog::default_session().setMinSeverity(binlog::Severity::info);
#endif
}

void bench_teardown()
{
  // stop the backend thread
  g_backend_done.store(true, std::memory_order_release);
  g_backend.join();
}
