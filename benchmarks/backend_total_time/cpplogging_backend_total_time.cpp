#include "logging/config.h"
#include "logging/logger.h"

#include "../cpplogging_file_appender.h"

#include <chrono>
#include <filesystem>
#include <memory>
#include <thread>

#include "utils.h"

/**
 * Built with the text layout and, with BENCH_CPPLOGGING_BINARY, with the binary layout
 */
int main()
{
  using namespace CppLogging;

  set_thread_affinity(1);

#if defined(BENCH_CPPLOGGING_BINARY)
  std::filesystem::path log_file{"benchmark_cpplogging_binary_backend_total_time.blog"};
  auto layout = std::make_shared<BinaryLayout>();
#else
  std::filesystem::path log_file{"benchmark_cpplogging_backend_total_time.log"};
  // CppLogging does not record the source location
  auto layout = std::make_shared<TextLayout>(
    "{UtcHour}:{UtcMinute}:{UtcSecond}.{Millisecond}{Microsecond}{Nanosecond} [{Thread}] {Level} {Message}{EndLine}");
#endif
  std::filesystem::remove(log_file);

  auto on_backend_start = []() { set_thread_affinity(5); };

  // The defaults: a queue of 8,192 records, blocking when it is full
  auto processor = std::make_shared<AsyncWaitFreeProcessor>(layout, false, 8192, false, on_backend_start);
  processor->appenders().push_back(std::make_shared<NoFsyncFileAppender>(CppCommon::Path{log_file.string()}, true));

  Config::ConfigLogger("bench_logger", processor);
  Config::Startup();
  Logger logger = Config::CreateLogger("bench_logger");

  logger.Info("Warm up");
  std::this_thread::sleep_for(std::chrono::seconds{1});

  // start counting the time until backend worker finishes
  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
  #define BENCH_LOG(...) logger.Info(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
  #include "many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { logger.Info("Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  logger.Error("End");

  // Joins the backend after it has processed every message, and closes the file
  processor->Stop();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
