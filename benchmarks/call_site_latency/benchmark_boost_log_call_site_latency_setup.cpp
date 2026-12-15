// Setup of benchmark_boost_log_call_site_latency.cpp, see CMakeLists.txt
#include "../bench_platform.h"

#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/log/attributes/clock.hpp>
#include <boost/log/attributes/counter.hpp>
#include <boost/log/attributes/current_thread_id.hpp>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/async_frontend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/log/trivial.hpp>
#include <boost/make_shared.hpp>
#include <boost/shared_ptr.hpp>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <optional>
#include <thread>

namespace logging = boost::log;
namespace sinks = boost::log::sinks;
namespace expr = boost::log::expressions;
namespace src = boost::log::sources;
namespace keywords = boost::log::keywords;
namespace attrs = boost::log::attributes;

// Type definitions for async sink
typedef sinks::asynchronous_sink<sinks::text_ostream_backend> async_sink_t;

using logger_t = src::severity_logger_mt<logging::trivial::severity_level>;

namespace
{
boost::shared_ptr<async_sink_t> g_sink;
std::thread g_feeding_thread;
std::optional<logger_t> g_logger;
} // namespace

logger_t& bench_setup()
{
  std::remove("benchmark_boost_log_call_site_latency.log");

  // Setup async sink
  boost::shared_ptr<sinks::text_ostream_backend> backend = boost::make_shared<sinks::text_ostream_backend>();

  backend->add_stream(
    boost::make_shared<std::ofstream>("benchmark_boost_log_call_site_latency.log"));
  backend->auto_flush(false);

  // The sink's feeding thread is started here and pinned to CPU 5. keywords::start_thread only takes
  // a bool, so the sink must not start its own thread.
  boost::shared_ptr<async_sink_t> sink = boost::make_shared<async_sink_t>(backend, keywords::start_thread = false);
  g_feeding_thread = std::thread(
    [sink]()
    {
      set_thread_affinity(5);
      sink->run();
    });

  // Set formatter - using optimized format with timestamp
  sink->set_formatter(expr::stream
                      << expr::format_date_time<boost::posix_time::ptime>("TimeStamp", "%H:%M:%S.%f")
                      << " [" << expr::attr<attrs::current_thread_id::value_type>("ThreadID") << "] "
                      << expr::attr<unsigned int>("LineID") << " " << logging::trivial::severity
                      << " "
                      // Optional hard-coded logger name
                      << "root " << expr::smessage);

  // Add the sink to the core
  logging::core::get()->add_sink(sink);
  g_sink = sink;

  // Add necessary attributes - LineID, ThreadID, and TimeStamp
  logging::core::get()->add_global_attribute("LineID", attrs::counter<unsigned int>(1));
  logging::core::get()->add_global_attribute("ThreadID", attrs::current_thread_id());
  logging::core::get()->add_global_attribute("TimeStamp", attrs::local_clock());

  // Create a persistent severity logger to avoid recreation on each log call
  // Shared by every logging thread, so the thread-safe logger
  logger_t& logger = g_logger.emplace();

  // Give the backend thread time to start
  std::this_thread::sleep_for(std::chrono::milliseconds(100));

  BOOST_LOG_SEV(logger, logging::trivial::info) << "Warm up";
  sink->flush();

#ifdef BENCH_SCENARIO_DISABLED
  // The disabled statement is below this level
  logging::core::get()->set_filter(logging::trivial::severity >= logging::trivial::info);
#endif

  return logger;
}

void bench_flush() { g_sink->flush(); }

void bench_teardown()
{
  // Stop logging and cleanup
  logging::core::get()->remove_sink(g_sink);
  g_sink->stop();
  g_feeding_thread.join();
  g_logger.reset();
  g_sink.reset();
}
