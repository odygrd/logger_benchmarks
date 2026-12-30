// Setup in benchmark_spdlog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#ifdef BENCH_SCENARIO_DISABLED
  // Compile the debug statement in, so its level is checked at runtime
  #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE
#endif

#include "spdlog/async_logger.h"
#include "spdlog/fmt/ranges.h"
#include "spdlog/spdlog.h"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#ifdef BENCH_SYNCHRONOUS
using logger_t = spdlog::logger;
#else
using logger_t = spdlog::async_logger;
#endif

// Starts the backend and creates the logger
std::shared_ptr<logger_t> bench_setup();

/***/
void spdlog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  auto logger = bench_setup();

  // Define a logging lambda
#if defined(BENCH_MANY_SITES)
  #define BENCH_LOG(...) SPDLOG_LOGGER_INFO(logger, __VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  auto log_func = [logger](uint64_t i, uint64_t j, double const& d)
  { SPDLOG_LOGGER_DEBUG(logger, "Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [logger](uint64_t i, uint64_t j, double d)
  { SPDLOG_LOGGER_INFO(logger, "Logging int: {}, int: {}, double: {}", i, j, d); };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [logger](uint64_t i, uint64_t j, std::string const& s)
  { SPDLOG_LOGGER_INFO(logger, "Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_VECTOR_LARGESTR)
  auto log_func = [logger](uint64_t i, uint64_t j, std::vector<std::string> const& s)
  { SPDLOG_LOGGER_INFO(logger, "Logging int: {}, int: {}, vector: {}", i, j, s); };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [logger](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    SPDLOG_LOGGER_INFO(logger, "req={} latency={:.3f}ms endpoint={} trace={} region={} status={}",
                       ev.req_id + i + j, ev.latency_ms, ev.endpoint, ev.trace_id,
                       std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = [logger]()
  {
    SPDLOG_LOGGER_INFO(logger, "Warm up");
    logger->flush();
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: Spdlog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}
/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  spdlog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
