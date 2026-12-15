// Setup of benchmark_fmtlog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

// The same definition as benchmark_fmtlog_call_site_latency.cpp, it changes fmtlog's inline code
#define FMTLOG_BLOCK 1

#include "fmtlog/fmtlog.h"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>

namespace
{
std::atomic<bool> g_backend_done{false};
std::thread g_backend;
} // namespace

void bench_setup()
{
  std::remove("fmtlog_call_site_latency_percentile_linux_benchmark.log");
  fmtlog::setLogFile("fmtlog_call_site_latency_percentile_linux_benchmark.log", true);

  // The application owns the polling loop. It never sleeps, the most responsive setting every
  // library is given where it has one.
  g_backend = std::thread(
    []()
    {
      // pin to cpu backend logging thread.
      set_thread_affinity(5);

      do
      {
        fmtlog::poll(false);
      } while (!g_backend_done.load(std::memory_order_acquire));

      fmtlog::poll(true);
    });

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level
  fmtlog::setLogLevel(fmtlog::INF);
#endif
}

void bench_teardown()
{
  // stop the backend thread
  g_backend_done.store(true, std::memory_order_release);
  g_backend.join();
}
