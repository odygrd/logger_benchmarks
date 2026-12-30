// Setup of ../call_site_latency/benchmark_quill_call_site_latency.cpp in synchronous mode
#include "../call_site_latency/benchmark_quill_frontend_options.h"

#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/Logger.h"
#include "quill/sinks/FileSink.h"

#include <utility>

using frontend_t = quill::FrontendImpl<CustomFrontendOptions>;
using logger_t = quill::LoggerImpl<CustomFrontendOptions>;

logger_t* bench_setup(char const* log_filename)
{
  // No backend thread: each log call writes its message and flushes the sink
  quill::BackendOptions backend_options;
  backend_options.synchronous = true;
  quill::Backend::start(backend_options);

  quill::FileSinkConfig file_sink_config;
  file_sink_config.set_open_mode('w');
  auto file_sink = frontend_t::create_or_get_sink<quill::FileSink>(log_filename, file_sink_config);

  logger_t* logger = frontend_t::create_or_get_logger(
    "root", std::move(file_sink),
    quill::PatternFormatterOptions{
      "%(time) [%(thread_id)] %(short_source_location) %(log_level) %(message)", "%H:%M:%S.%Qns",
      quill::Timezone::GmtTime, false});

  // Measure enabled logging regardless of the application environment.
  logger->set_log_level(quill::LogLevel::Info);

  return logger;
}
