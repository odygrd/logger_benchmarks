// Setup in benchmark_reckless_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include "reckless/severity_log.hpp"

#include <string>

using log_t = reckless::severity_log<reckless::indent<4>, ' ', reckless::severity_field, reckless::timestamp_field>;

// Starts the backend and creates the log
log_t& bench_setup();

// Destroys the log and its writer
void bench_teardown();

/***/
void reckless_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  log_t& g_log = bench_setup();

#if defined(BENCH_MANY_SITES)
  #define BENCH_PRINTF(...) g_log.info(__VA_ARGS__)
  #define BENCH_UINT "%d"
  #define BENCH_STRING(s) (s)
  #include "many_sites.inc"
  #undef BENCH_STRING
  #undef BENCH_UINT
  #undef BENCH_PRINTF
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [&g_log](uint64_t i, uint64_t j, double d) {
    g_log.info("Logging int: %d, int: %d, double: %f", i, j, d);
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [&g_log](uint64_t i, uint64_t j, std::string const& s) {
    g_log.info("Logging int: %d, int: %d, string: %s", i, j, s);
  };
#elif defined(BENCH_MULTI_STR)
  // Reckless has no std::string_view: the std::string_view argument is the string it views
  auto log_func = [&g_log](uint64_t i, uint64_t j, BenchMultiStr const& ev) {
    g_log.info("req=%d latency=%.3fms endpoint=%s trace=%s region=%s status=%s", ev.req_id + i + j,
               ev.latency_ms, ev.endpoint, ev.trace_id, ev.region_owner, ev.status);
  };
#endif

  auto on_start = [&g_log]()
  {
    g_log.info("Warm up");
    g_log.flush();
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: Reckless - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  reckless_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
