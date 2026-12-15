// Setup of benchmark_bqlog_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include "bq_log/bq_log.h"

bq::log bench_setup()
{
  // BqLog does not expose its backend worker affinity. tools/run_all.py starts this process on
  // CPU 5 so the worker inherits that affinity before the benchmark moves caller threads.
  // On Windows the worker is pinned explicitly instead.

// The worker never sleeps, the most responsive setting every library is given where it has one
#define BQLOG_WORKER_CONFIG "log.worker_interval_ms=0\n"
#if defined(BENCH_SCENARIO_DISABLED)
  #define BQLOG_LEVELS "[info,warning,error,fatal]"
#else
  #define BQLOG_LEVELS "[all]"
#endif
  bq::log log_obj = bq::log::create_log("text", BQLOG_WORKER_CONFIG R"(
        log.thread_mode=async
        log.reliable_level=normal
        appenders_config.appender_0.type=text_file
        appenders_config.appender_0.levels=)" BQLOG_LEVELS R"(
        appenders_config.appender_0.file_name= bqlog_call_site_latency_percentile_linux_benchmark.log
        appenders_config.appender_0.capacity_limit= 1
    )");

  pin_other_threads_on_windows(5);

  return log_obj;
}
