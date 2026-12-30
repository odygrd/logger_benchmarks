#include "../lwlog_logger.h"

#include "../backend_total_time/utils.h"

#include <chrono>
#include <filesystem>
#include <memory>

int main()
{
  set_thread_affinity(1);

  // The logger appends to an existing file
  std::filesystem::path const log_file{"./benchmark_lwlog_throughput_sync.log"};
  std::filesystem::remove(log_file);

  // By default lwlog flushes the file after every message
  auto logger = std::make_unique<LwlogLogger>("bench_logger", log_file.string());
  logger->set_pattern("%T.%E [%t] %$:%# %l %v");

  logger->info("Warm up");

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG(...) logger->info(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { logger->info("Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  logger->error("End");
  logger.reset();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
