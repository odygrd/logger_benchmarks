// Setup of ../call_site_latency/benchmark_boost_log_call_site_latency.cpp with a synchronous sink
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/log/attributes/clock.hpp>
#include <boost/log/attributes/counter.hpp>
#include <boost/log/attributes/current_thread_id.hpp>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/sync_frontend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/log/trivial.hpp>
#include <boost/make_shared.hpp>
#include <boost/shared_ptr.hpp>

#include <fstream>
#include <optional>

namespace logging = boost::log;
namespace sinks = boost::log::sinks;
namespace expr = boost::log::expressions;
namespace src = boost::log::sources;
namespace attrs = boost::log::attributes;

using sink_t = sinks::synchronous_sink<sinks::text_ostream_backend>;
using logger_t = src::severity_logger_mt<logging::trivial::severity_level>;

namespace
{
boost::shared_ptr<sink_t> g_sink;
std::optional<logger_t> g_logger;
} // namespace

logger_t& bench_setup()
{
  auto backend = boost::make_shared<sinks::text_ostream_backend>();
  backend->add_stream(
    boost::make_shared<std::ofstream>("benchmark_boost_log_sync_call_site_latency.log"));

#ifndef BENCH_SYNC_BUFFERED
  backend->auto_flush(true);
#endif

  g_sink = boost::make_shared<sink_t>(backend);
  g_sink->set_formatter(
    expr::stream << expr::format_date_time<boost::posix_time::ptime>("TimeStamp", "%H:%M:%S.%f")
                 << " [" << expr::attr<attrs::current_thread_id::value_type>("ThreadID") << "] "
                 << expr::attr<unsigned int>("LineID") << " " << logging::trivial::severity << " "
                 << expr::smessage);

  logging::core::get()->add_sink(g_sink);
  logging::core::get()->add_global_attribute("LineID", attrs::counter<unsigned int>(1));
  logging::core::get()->add_global_attribute("ThreadID", attrs::current_thread_id());
  logging::core::get()->add_global_attribute("TimeStamp", attrs::local_clock());

  return g_logger.emplace();
}

void bench_flush() { g_sink->flush(); }

void bench_teardown()
{
  logging::core::get()->remove_sink(g_sink);
  g_logger.reset();
  g_sink.reset();
}
