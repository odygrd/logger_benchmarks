// Setup in benchmark_fmtlog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

// Block when the queue is full instead of dropping the message, as every other library does
#define FMTLOG_BLOCK 1

#include "fmt/ranges.h"
#include "fmtlog/fmtlog.h"
#include <iostream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

// Starts the backend thread
void bench_setup();

// Stops the backend thread
void bench_teardown();

/***/
void fmtlog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bench_setup();

#if defined(BENCH_MANY_SITES)
  #define BENCH_LOG(...) FMTLOG(fmtlog::INF, __VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  auto log_func = [](uint64_t i, uint64_t j, double const& d)
  { FMTLOG(fmtlog::DBG, "Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d)
  { FMTLOG(fmtlog::INF, "Logging int: {}, int: {}, double: {}", i, j, d); };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::string const& s)
  { FMTLOG(fmtlog::INF, "Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_VECTOR_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::vector<std::string> const& s)
  { FMTLOG(fmtlog::INF, "Logging int: {}, int: {}, vector: {}", i, j, s); };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    FMTLOG(fmtlog::INF, "req={} latency={:.3f}ms endpoint={} trace={} region={} status={}", ev.req_id + i + j,
           ev.latency_ms, ev.endpoint, ev.trace_id, std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = []()
  {
    FMTLOG(fmtlog::INF, "Warm up");
    std::this_thread::sleep_for(std::chrono::seconds{1});
  };

  auto on_exit = []() { };

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: fmtlog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  fmtlog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
