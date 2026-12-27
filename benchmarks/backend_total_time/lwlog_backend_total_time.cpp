#include "../lwlog_logger.h"

#include <chrono>
#include <filesystem>
#include <memory>
#include <thread>

#include "utils.h"

/**
 * lwlog has no flush: destroying the logger waits until the backend has written every message
 */
int main()
{
  set_thread_affinity(1);

  std::filesystem::path log_file{"./benchmark_lwlog_backend_total_time.log"};
  std::filesystem::remove(log_file);

  auto logger = std::make_unique<LwlogLogger>("bench_logger", log_file.string());
  // The time and the thread id are the backend's: lwlog reads both when it writes the message
  logger->set_pattern("%T.%E [%t] %$:%# %l %v");
  pin_other_threads_on_windows(5);

  logger->info("Warm up");
  std::this_thread::sleep_for(std::chrono::seconds{1});

  // start counting the time until backend worker finishes
  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
  #define BENCH_LOG(...) logger->info(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
  #include "many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { logger->info("Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  logger->error("End");

  // block until all messages are flushed
  logger.reset();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
