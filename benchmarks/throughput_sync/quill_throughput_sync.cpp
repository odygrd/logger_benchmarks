#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/LogMacros.h"
#include "quill/Logger.h"
#include "quill/sinks/FileSink.h"

#include "../backend_total_time/utils.h"

#include <chrono>
#include <filesystem>
#include <utility>

int main()
{
  set_thread_affinity(1);

  std::filesystem::path const log_file{"benchmark_quill_throughput_sync.log"};

  // No backend thread: each log call writes its message and flushes the sink
  quill::BackendOptions backend_options;
  backend_options.synchronous = true;
  quill::Backend::start(backend_options);

  quill::FileSinkConfig file_sink_config;
  file_sink_config.set_open_mode('w');
  auto file_sink = quill::Frontend::create_or_get_sink<quill::FileSink>(log_file, file_sink_config);

  quill::Logger* logger = quill::Frontend::create_or_get_logger(
    "root", std::move(file_sink),
    quill::PatternFormatterOptions{
      "%(time) [%(thread_id)] %(short_source_location) %(log_level) %(message)", "%H:%M:%S.%Qns",
      quill::Timezone::GmtTime, false});

  // Measure enabled logging regardless of the application environment.
  logger->set_log_level(quill::LogLevel::Info);

  LOG_INFO(logger, "Warm up");

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG(fmt, ...) LOG_INFO(logger, fmt, __VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { LOG_INFO(logger, "Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  LOG_ERROR(logger, "End");
  logger->flush_log();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
