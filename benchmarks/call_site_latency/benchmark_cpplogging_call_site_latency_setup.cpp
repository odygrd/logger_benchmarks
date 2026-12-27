// Setup of benchmark_cpplogging_call_site_latency.cpp, see CMakeLists.txt
#include "logging/config.h"
#include "logging/logger.h"

#include "../bench_platform.h"
#include "../cpplogging_file_appender.h"

#include <chrono>
#include <cstdio>
#include <memory>
#include <thread>

CppLogging::Logger bench_setup()
{
  using namespace CppLogging;

  char const* const log_file = "cpplogging_call_site_latency_percentile_linux_benchmark.log";
  std::remove(log_file);

  // CppLogging does not record the source location
  auto layout = std::make_shared<TextLayout>(
    "{UtcHour}:{UtcMinute}:{UtcSecond}.{Millisecond}{Microsecond}{Nanosecond} [{Thread}] {Level} {Logger} - "
    "{Message}{EndLine}");

  auto on_backend_start = []()
  {
    // Pin the backend thread away from the producers
    set_thread_affinity(5);
  };

  // The defaults: a queue of 8,192 records, blocking when it is full
  auto processor = std::make_shared<AsyncWaitFreeProcessor>(layout, false, 8192, false, on_backend_start);
  processor->appenders().push_back(std::make_shared<NoFsyncFileAppender>(CppCommon::Path{log_file}, true));

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level, see benchmark_cpplogging_call_site_latency.cpp
  processor->filters().push_back(std::make_shared<LevelFilter>(Level::FATAL, Level::WARN));
#endif

  Config::ConfigLogger("bench_logger", processor);
  Config::Startup();

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

  return Config::CreateLogger("bench_logger");
}

void bench_teardown() { CppLogging::Config::Shutdown(); }
