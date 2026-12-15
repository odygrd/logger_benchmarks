// Setup of benchmark_g3log_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "g3log/g3log.hpp"
#include "g3log/logworker.hpp"

#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

namespace
{
std::unique_ptr<g3::LogWorker> g_worker;
std::unique_ptr<g3::FileSinkHandle> g_handle;
} // namespace

void bench_setup()
{
  std::remove("g3log_call_site_latency_percentile_linux_benchmark.log");

  // g3log does not expose its worker thread handle. Pin this thread before
  // creating the worker so the worker inherits the backend CPU.
  set_thread_affinity(5);
  g_worker = g3::LogWorker::createLogWorker();
  g_handle = g_worker->addDefaultLogger("g2log_logger", "./");
  g3::initializeLogging(g_worker.get());
  pin_other_threads_on_windows(5);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));
}

void bench_teardown()
{
  g_handle.reset();
  g_worker.reset();
}
