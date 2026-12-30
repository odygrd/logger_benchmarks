#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/log/attributes/clock.hpp>
#include <boost/log/attributes/counter.hpp>
#include <boost/log/attributes/current_thread_id.hpp>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/sync_frontend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/log/trivial.hpp>
#include <boost/make_shared.hpp>
#include <boost/shared_ptr.hpp>

#include "../backend_total_time/utils.h"

#include <chrono>
#include <filesystem>
#include <fstream>

namespace logging = boost::log;
namespace sinks = boost::log::sinks;
namespace expr = boost::log::expressions;
namespace src = boost::log::sources;
namespace attrs = boost::log::attributes;

using sink_t = sinks::synchronous_sink<sinks::text_ostream_backend>;

int main()
{
  set_thread_affinity(1);

  std::filesystem::path const log_file{"benchmark_boost_log_throughput_sync.log"};

  auto backend = boost::make_shared<sinks::text_ostream_backend>();
  backend->add_stream(boost::make_shared<std::ofstream>(log_file));

#ifndef BENCH_SYNC_BUFFERED
  backend->auto_flush(true);
#endif

  auto sink = boost::make_shared<sink_t>(backend);
  sink->set_formatter(expr::stream
                      << expr::format_date_time<boost::posix_time::ptime>("TimeStamp", "%H:%M:%S.%f")
                      << " [" << expr::attr<attrs::current_thread_id::value_type>("ThreadID")
                      << "] " << expr::attr<unsigned int>("LineID") << " "
                      << logging::trivial::severity << " " << expr::smessage);

  logging::core::get()->add_sink(sink);
  logging::core::get()->add_global_attribute("LineID", attrs::counter<unsigned int>(1));
  logging::core::get()->add_global_attribute("ThreadID", attrs::current_thread_id());
  logging::core::get()->add_global_attribute("TimeStamp", attrs::local_clock());

  // Shared by every logging thread, so the thread-safe logger
  src::severity_logger_mt<logging::trivial::severity_level> logger;

  BOOST_LOG_SEV(logger, logging::trivial::info) << "Warm up";

  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
#define BENCH_LOG_STREAM(stream) BOOST_LOG_SEV(logger, logging::trivial::info) stream
  auto log_statement = [&](size_t iteration)
  {
#include "../backend_total_time/many_statements/stream.inc"
  };

  // Each producer logs a warm-up line first, so its per-thread state is created before timing
  auto on_producer_start = [&](size_t)
  { BOOST_LOG_SEV(logger, logging::trivial::info) << "Warm up"; };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);
  BOOST_LOG_SEV(logger, logging::trivial::error) << "End";
  sink->flush();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
