// Setup in benchmark_cpplogging_call_site_latency_setup.cpp, see CMakeLists.txt
#if defined(_WIN32)
  // Before windows.h, whose macros ERROR and Yield are names in CppLogging
  #include "logging/logger.h"
#endif

#include "call_site_latency_bench.h"

#include "logging/logger.h"

#include <string>
#include <string_view>
#include <vector>

// Starts the backend and creates the logger
CppLogging::Logger bench_setup();
void bench_teardown();

/***/
void cpplogging_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  // Captured by reference: the destructor of a Logger flushes
  CppLogging::Logger logger = bench_setup();

#if defined(BENCH_MANY_SITES)
  #define BENCH_LOG(...) logger.Info(__VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level. Release builds of CppLogging compile Debug() out, so this logs at
  // INFO with the level set to WARN
  auto log_func = [&logger](uint64_t i, uint64_t j, double const& d)
  { logger.Info("Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [&logger](uint64_t i, uint64_t j, double d)
  { logger.Info("Logging int: {}, int: {}, double: {}", i, j, d); };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [&logger](uint64_t i, uint64_t j, std::string const& s)
  { logger.Info("Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [&logger](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    logger.Info("req={} latency={:.3f}ms endpoint={} trace={} region={} status={}", ev.req_id + i + j,
                ev.latency_ms, ev.endpoint, ev.trace_id, std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = [&logger]()
  {
    logger.Info("Warm up");
    logger.Flush();
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: CppLogging - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}
/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  cpplogging_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
