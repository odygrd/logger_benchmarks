// Setup in benchmark_boost_log_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/trivial.hpp>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace logging = boost::log;
namespace src = boost::log::sources;
namespace keywords = boost::log::keywords;

using logger_t = src::severity_logger_mt<logging::trivial::severity_level>;

// Starts the backend, creates the logger and logs a first message
logger_t& bench_setup();

// Flushes the sink
void bench_flush();

// Stops the backend
void bench_teardown();

void boost_log_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  logger_t& logger = bench_setup();

  // Define logging lambda based on benchmark type
#if defined(BENCH_MANY_SITES)
  char const* benchmark_type = "[benchmark_type: many_sites]";
  #define BENCH_STREAM BOOST_LOG_SEV(logger, logging::trivial::info)
  #define BENCH_VIEW(s) std::string_view{s}
  #include "many_sites.inc"
  #undef BENCH_VIEW
  #undef BENCH_STREAM
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  char const* benchmark_type = "[benchmark_type: int_int_double]";

  auto log_func = [&logger](uint64_t i, uint64_t j, double const& d)
  {
    BOOST_LOG_SEV(logger, logging::trivial::debug)
      << "Logging int: " << i << ", int: " << j << ", double: " << BENCH_DISABLED_ARG(d);
  };
#elif defined(BENCH_INT_INT_DOUBLE)
  char const* benchmark_type = "[benchmark_type: int_int_double]";

  auto log_func = [&logger](uint64_t i, uint64_t j, double d)
  {
    BOOST_LOG_SEV(logger, logging::trivial::info)
      << "Logging int: " << i << ", int: " << j << ", double: " << d;
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  char const* benchmark_type = "[benchmark_type: int_int_largestr]";

  auto log_func = [&logger](uint64_t i, uint64_t j, std::string const& s)
  {
    BOOST_LOG_SEV(logger, logging::trivial::info)
      << "Logging int: " << i << ", int: " << j << ", string: " << s;
  };
#elif defined(BENCH_VECTOR_LARGESTR)
  char const* benchmark_type = "[benchmark_type: vector_largestr]";

  auto log_func = [&logger](uint64_t i, uint64_t j, std::vector<std::string> const& v)
  {
    logging::record record = logger.open_record(keywords::severity = logging::trivial::info);
    if (record)
    {
      logging::record_ostream stream{record};
      stream << "Logging int: " << i << ", int: " << j << ", vector: [";
      for (size_t idx = 0; idx < v.size(); ++idx)
      {
        if (idx > 0)
          stream << ", ";
        stream << '"' << v[idx] << '"';
      }
      stream << "]";
      stream.flush();
      logger.push_record(std::move(record));
    }
  };
#elif defined(BENCH_MULTI_STR)
  char const* benchmark_type = "[benchmark_type: multi_str]";

  auto log_func = [&logger](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    BOOST_LOG_SEV(logger, logging::trivial::info)
      << "req=" << (ev.req_id + i + j) << " latency=" << ev.latency_ms << "ms endpoint=" << ev.endpoint
      << " trace=" << ev.trace_id << " region=" << std::string_view{ev.region_owner} << " status=" << ev.status;
  };
#else
  static_assert(false,
                "define BENCH_INT_INT_DOUBLE, BENCH_INT_INT_LARGESTR, BENCH_VECTOR_LARGESTR, "
                "BENCH_MULTI_STR, or BENCH_MANY_SITES");
#endif

  auto on_start = [&logger]()
  {
    BOOST_LOG_SEV(logger, logging::trivial::info) << "Warm up";
    bench_flush();
  };

  auto on_exit = []()
  {
    bench_flush();
    // Give time for async processing to complete
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  };

  // Run the benchmark for n threads
  std::string benchmark_name = "Logger: Boost.Log - Benchmark: Caller Thread Latency, Async";
  benchmark_name += " - ";
  benchmark_name += benchmark_type;

  for (auto thread_count : thread_count_array)
  {
    run_benchmark(benchmark_name.c_str(), thread_count, num_iterations_per_thread,
                  MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  boost_log_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
