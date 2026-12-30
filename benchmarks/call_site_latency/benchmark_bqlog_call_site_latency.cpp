// Setup in benchmark_bqlog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"
#include "bq_log/bq_log.h"
#include <atomic>
#include <iostream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#ifdef BENCH_SYNCHRONOUS
  // The fast mode macros need the buffer of the asynchronous modes
  #define BENCH_BQLOG_INFO(...) log_obj.info(__VA_ARGS__)
#else
  #define BENCH_BQLOG_INFO(...) BQ_LOG_FAST_INFO(log_obj, __VA_ARGS__)
#endif

// Starts the backend and creates the log
bq::log bench_setup();

/***/
void bqlog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bq::log log_obj = bench_setup();

#if defined(BENCH_MANY_SITES)
  // BqLog pads a double with trailing zeros unless precision is specified.
  #define BENCH_PRICE "{:.3f}"
  #define BENCH_LOG(...) BENCH_BQLOG_INFO(__VA_ARGS__)
  #include "many_sites.inc"
  #undef BENCH_LOG
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  auto log_func = [&log_obj](uint64_t i, uint64_t j, double const& d)
  { BQ_LOG_FAST_DEBUG(log_obj, "Logging int: {}, int: {}, double: {}", i, j, BENCH_DISABLED_ARG(d)); };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [&log_obj](uint64_t i, uint64_t j, double d)
  { BENCH_BQLOG_INFO("Logging int: {}, int: {}, double: {}", i, j, d); };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [&log_obj](uint64_t i, uint64_t j, std::string const& s)
  { BENCH_BQLOG_INFO("Logging int: {}, int: {}, string: {}", i, j, s); };
#elif defined(BENCH_VECTOR_LARGESTR)
  auto log_func = [&log_obj](uint64_t i, uint64_t j, std::vector<std::string> const& s)
  { /** BENCH_BQLOG_INFO("Logging int: {}, int: {}, vector: {}", i, j, s); **/ };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [&log_obj](uint64_t i, uint64_t j, BenchMultiStr const& ev)
  {
    BENCH_BQLOG_INFO("req={} latency={:.3f}ms endpoint={} trace={} region={} status={}",
                     ev.req_id + i + j, ev.latency_ms, ev.endpoint, ev.trace_id,
                     std::string_view{ev.region_owner}, ev.status);
  };
#endif

  auto on_start = [&log_obj]()
  {
    BENCH_BQLOG_INFO("Warm up");
    log_obj.force_flush();
  };

  auto on_exit = []() { };

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: bqlog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  bqlog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
