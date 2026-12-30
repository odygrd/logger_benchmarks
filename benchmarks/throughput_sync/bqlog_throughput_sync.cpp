#include "bq_log/bq_log.h"

#include "../backend_total_time/utils.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <string>

int main()
{
  set_thread_affinity(1);

  // BqLog adds the date and a number to the name of the file
  std::time_t const now = std::time(nullptr);
  char date[9];
  std::strftime(date, sizeof(date), "%Y%m%d", std::localtime(&now));
  std::filesystem::path const log_file{std::string{"benchmark_bqlog_throughput_sync_"} + date +
                                       "_1.log"};

  // Every call writes its message to the file, with no setting for it
  bq::log log_obj = bq::log::create_log("text", R"(
        log.thread_mode=sync
        appenders_config.appender_0.type=text_file
        appenders_config.appender_0.levels=[all]
        appenders_config.appender_0.file_name= benchmark_bqlog_throughput_sync
    )");

  // BqLog starts its worker thread in every mode
  pin_other_threads(5);

  log_obj.info("Warm up");

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG(...) log_obj.info(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/fmt.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t) { log_obj.info("Warm up"); };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  log_obj.error("End");
  log_obj.force_flush();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
