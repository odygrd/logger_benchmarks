// Setup of ../call_site_latency/benchmark_cpplogging_call_site_latency.cpp with a synchronous processor
#include "logging/config.h"
#include "logging/logger.h"
#include "logging/processors/sync_processor.h"

#include "../cpplogging_file_appender.h"

#include <memory>

CppLogging::Logger bench_setup()
{
  using namespace CppLogging;

  CppCommon::Path const log_file{"benchmark_cpplogging_sync_call_site_latency.log"};

  // CppLogging does not record the source location
  auto layout = std::make_shared<TextLayout>(
    "{UtcHour}:{UtcMinute}:{UtcSecond}.{Millisecond}{Microsecond}{Nanosecond} [{Thread}] {Level} "
    "{Message}{EndLine}");
  auto processor = std::make_shared<SyncProcessor>(layout);

#ifdef BENCH_SYNC_BUFFERED
  constexpr bool truncate = true;
  processor->appenders().push_back(std::make_shared<NoFsyncFileAppender>(log_file, truncate));
#else
  processor->appenders().push_back(std::make_shared<UnbufferedFileAppender>(log_file));
#endif

  Config::ConfigLogger("bench_logger", processor);
  Config::Startup();

  return Config::CreateLogger("bench_logger");
}

void bench_teardown() { CppLogging::Config::Shutdown(); }
