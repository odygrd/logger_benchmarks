// Setup of ../call_site_latency/benchmark_bqlog_call_site_latency.cpp with a synchronous log
#include "../bench_platform.h"

#include "bq_log/bq_log.h"

bq::log bench_setup()
{
  // Every call writes its message to the file, with no setting for it
  bq::log log_obj = bq::log::create_log("text", R"(
        log.thread_mode=sync
        appenders_config.appender_0.type=text_file
        appenders_config.appender_0.levels=[all]
        appenders_config.appender_0.file_name= benchmark_bqlog_sync_call_site_latency
    )");

  // BqLog starts its worker thread in every mode
  pin_other_threads(5);

  return log_obj;
}
