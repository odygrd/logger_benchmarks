// Setup in benchmark_ms_binlog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"
#include <iostream>
#include <thread>

#include "binlog/binlog.hpp"

#include <string>
#include <string_view>

// Starts the backend thread
void bench_setup();

// Stops the backend thread
void bench_teardown();

/***/
void binlog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bench_setup();

  // --- Benchmark ---
  // Define a logging lambda
#if defined(BENCH_MANY_SITES)
  #define BENCH_LOG(...) BINLOG_INFO(__VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  auto log_func = [](uint64_t i, uint64_t j, double const& d)
  { BINLOG_DEBUG("Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d) {
    BINLOG_INFO("Logging int: {}, int: {}, double: {}", i, j, d);
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::string const& s)
  { BINLOG_INFO("Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_VECTOR_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::vector<std::string> const& s)
  { BINLOG_INFO("Logging int: {}, int: {}, vector: {}", i, j, s); };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    BINLOG_INFO("req={} latency={}ms endpoint={} trace={} region={} status={}", ev.req_id + i + j,
                ev.latency_ms, ev.endpoint, ev.trace_id, std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = []()
  {
    BINLOG_INFO("Warm up");
    std::this_thread::sleep_for(std::chrono::seconds{1});
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: Ms binLog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  binlog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
