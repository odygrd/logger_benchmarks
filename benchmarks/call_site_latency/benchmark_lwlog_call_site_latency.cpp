// Setup in benchmark_lwlog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include "../lwlog_logger.h"

#include <string>
#include <string_view>
#include <vector>

// Starts the backend and creates the logger
LwlogLogger* bench_setup();
void bench_teardown();

/***/
void lwlog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  LwlogLogger* logger = bench_setup();

#if defined(BENCH_MANY_SITES)
  #define BENCH_LOG(...) logger->info(__VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level. lwlog checks the level on the backend, so it is queued like any other
  auto log_func = [logger](uint64_t i, uint64_t j, double const& d)
  { logger->debug("Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [logger](uint64_t i, uint64_t j, double d)
  { logger->info("Logging int: {}, int: {}, double: {}", i, j, d); };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [logger](uint64_t i, uint64_t j, std::string const& s)
  { logger->info("Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_MULTI_STR)
  // lwlog has no format specifications: the double is written with the digits it needs, at most three here
  auto log_func = [logger](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    logger->info("req={} latency={}ms endpoint={} trace={} region={} status={}", ev.req_id + i + j, ev.latency_ms,
                 ev.endpoint, ev.trace_id, std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = [logger]()
  {
    // lwlog has no flush
    logger->info("Warm up");
    std::this_thread::sleep_for(std::chrono::seconds{1});
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: lwlog - Benchmark: Caller Thread Latency", thread_count, num_iterations_per_thread,
                  MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);

#ifdef BENCH_SYNCHRONOUS
  // With several threads the synchronous logger crashes: they share its message buffer without a lock
  lwlog_benchmark({1}, ITERATIONS);
#else
  lwlog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
#endif
}
