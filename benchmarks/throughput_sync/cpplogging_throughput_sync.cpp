#include "logging/config.h"
#include "logging/logger.h"
#include "logging/processors/sync_processor.h"

#include "../backend_total_time/utils.h"
#include "../cpplogging_file_appender.h"

#include <chrono>
#include <filesystem>
#include <memory>

int main()
{
  using namespace CppLogging;

  set_thread_affinity(1);

  std::filesystem::path const log_file{"benchmark_cpplogging_throughput_sync.log"};

  // CppLogging does not record the source location
  auto layout = std::make_shared<TextLayout>(
    "{UtcHour}:{UtcMinute}:{UtcSecond}.{Millisecond}{Microsecond}{Nanosecond} [{Thread}] {Level} "
    "{Message}{EndLine}");
  auto processor = std::make_shared<SyncProcessor>(layout);

#ifdef BENCH_SYNC_BUFFERED
  constexpr bool truncate = true;
  processor->appenders().push_back(
    std::make_shared<NoFsyncFileAppender>(CppCommon::Path{log_file.string()}, truncate));
#else
  processor->appenders().push_back(std::make_shared<UnbufferedFileAppender>(CppCommon::Path{log_file.string()}));
#endif

  Config::ConfigLogger("bench_logger", processor);
  Config::Startup();
  Logger logger = Config::CreateLogger("bench_logger");

  logger.Info("Warm up");

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG(...) logger.Info(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { logger.Info("Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  logger.Error("End");
  // Writes the messages that are still in the buffer and closes the file
  processor->Stop();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
