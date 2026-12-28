#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/LogMacros.h"
#include "quill/Logger.h"
#include "quill/sinks/CompactFileSink.h"

#include <filesystem>

#include "utils.h"

#include <chrono>
#include <iostream>

/**
 * The compact binary log of Quill, with the same settings as quill_backend_total_time.cpp. The
 * backend worker just spins, so we just measure the total time elapsed for total_iterations
 */
int main()
{
  std::filesystem::path log_file{"benchmark_quill_compact_backend_total_time.qlog"};
  std::remove(log_file.string().c_str());

  // main thread affinity
  quill::detail::set_cpu_affinity({static_cast<uint16_t>(bench_cpu(1))});

  // Setup
  quill::BackendOptions backend_options;
  backend_options.cpu_affinity = {static_cast<uint16_t>(bench_cpu(5))};
  backend_options.sleep_duration = std::chrono::nanoseconds{0};
  quill::Backend::start(backend_options);

  // Frontend
  auto file_sink = quill::Frontend::create_or_get_sink<quill::CompactFileSink>(
    log_file,
    []()
    {
      quill::FileSinkConfig cfg;
      cfg.set_open_mode('w');
      cfg.set_filename_append_option(quill::FilenameAppendOption::None);
      return cfg;
    }(),
    quill::FileEventNotifier{});

  quill::Logger* logger = quill::Frontend::create_or_get_logger(
    "root", std::move(file_sink),
    quill::PatternFormatterOptions{
      "%(time) [%(thread_id)] %(short_source_location) %(log_level) %(message)", "%H:%M:%S.%Qns",
      quill::Timezone::GmtTime, false});

  // Measure enabled logging regardless of the application environment.
  logger->set_log_level(quill::LogLevel::Info);

  LOG_INFO(logger, "Warm up");
  logger->flush_log(0);

  // start counting the time until backend worker finishes
  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
  #define BENCH_LOG(fmt, ...) LOG_INFO(logger, fmt, __VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
  #include "many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { LOG_INFO(logger, "Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  auto const start_time = times.start;
  LOG_ERROR(logger, "End");

  // block until all messages are flushed
  logger->flush_log(0);

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
