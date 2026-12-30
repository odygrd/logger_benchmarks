#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/spdlog.h"

#include "../backend_total_time/utils.h"

#include <chrono>
#include <filesystem>
#include <memory>
#include <utility>

int main()
{
  set_thread_affinity(1);

  std::filesystem::path const log_file{"benchmark_spdlog_throughput_sync.log"};

  spdlog::set_automatic_registration(false);

  constexpr bool truncate = true;
  auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(log_file.string(), truncate);
  auto logger = std::make_shared<spdlog::logger>("bench_logger", std::move(sink));
  logger->set_pattern("%T.%F [%t] %s:%# %l %v");

#ifndef BENCH_SYNC_BUFFERED
  logger->flush_on(spdlog::level::trace);
#endif

  SPDLOG_LOGGER_INFO(logger, "Warm up");

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG(...) SPDLOG_LOGGER_INFO(logger, __VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { SPDLOG_LOGGER_INFO(logger, "Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  SPDLOG_LOGGER_ERROR(logger, "End");
  logger->flush();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
