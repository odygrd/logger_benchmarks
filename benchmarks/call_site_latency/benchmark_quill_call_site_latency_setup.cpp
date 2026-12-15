// Setup of benchmark_quill_call_site_latency.cpp and
// benchmark_quill_with_functions_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"
#include "benchmark_quill_frontend_options.h"

#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/Logger.h"
#include "quill/sinks/FileSink.h"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <thread>
#include <utility>

using frontend_t = quill::FrontendImpl<CustomFrontendOptions>;
using logger_t = quill::LoggerImpl<CustomFrontendOptions>;

logger_t* bench_setup(char const* log_filename)
{
  std::remove(log_filename);

  // Setup
  quill::BackendOptions backend_options;
  backend_options.cpu_affinity = {static_cast<uint16_t>(bench_cpu(5))};
  // The backend never sleeps, the most responsive setting every library is given where it has one
  backend_options.sleep_duration = std::chrono::nanoseconds{0};
  quill::Backend::start(backend_options);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

  // Frontend
  auto file_sink = frontend_t::create_or_get_sink<quill::FileSink>(
    log_filename,
    []()
    {
      quill::FileSinkConfig cfg;
      cfg.set_open_mode('w');
      cfg.set_filename_append_option(quill::FilenameAppendOption::None);
      return cfg;
    }(),
    quill::FileEventNotifier{});

  logger_t* logger =
    frontend_t::create_or_get_logger("root", std::move(file_sink),
    quill::PatternFormatterOptions{"%(time) [%(thread_id)] %(short_source_location:<28) "
                                   "LOG_%(log_level:<9) %(logger:<12) %(message)",
                                   "%H:%M:%S.%Qns", quill::Timezone::GmtTime, false});

  // Measure enabled logging regardless of the application environment.
  logger->set_log_level(quill::LogLevel::Info);

  return logger;
}
