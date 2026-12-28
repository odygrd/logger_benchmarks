// Setup in benchmark_haclog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include "haclog/haclog.h"

#include <cinttypes>
#include <string>
#include <vector>

// Starts the backend
void bench_setup();

/***/
void haclog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bench_setup();

  // haclog takes C strings only
#if defined(BENCH_MANY_SITES)
  #define BENCH_PRINTF(...) HACLOG_INFO(__VA_ARGS__)
  #define BENCH_UINT "%" PRIu64
  #define BENCH_STRING(s) (s).c_str()
  #include "many_sites.inc"
  #undef BENCH_STRING
  #undef BENCH_UINT
  #undef BENCH_PRINTF
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  auto log_func = [](uint64_t i, uint64_t j, double const& d) {
    HACLOG_DEBUG("Logging int: %" PRIu64 ", int: %" PRIu64 ", double: %f", i, j, BENCH_DISABLED_ARG(d));
  };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d) {
    HACLOG_INFO("Logging int: %" PRIu64 ", int: %" PRIu64 ", double: %f", i, j, d);
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::string const& s) {
    HACLOG_INFO("Logging int: %" PRIu64 ", int: %" PRIu64 ", string: %s", i, j, s.c_str());
  };
#elif defined(BENCH_MULTI_STR)
  // The std::string_view argument is the string it views
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev) {
    HACLOG_INFO("req=%" PRIu64 " latency=%.3fms endpoint=%s trace=%s region=%s status=%s", ev.req_id + i + j,
                ev.latency_ms, ev.endpoint.c_str(), ev.trace_id.c_str(), ev.region_owner.c_str(), ev.status);
  };
#endif

  auto on_start = []()
  {
    // Allocates the thread's buffer
    HACLOG_INFO("Warm up");
    haclog_bytes_buffer_join(haclog_thread_context_get()->bytes_buf);
  };

  // Waits until the backend has read the thread's buffer, then frees it
  auto on_exit = []() { haclog_thread_context_cleanup(); };

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: haclog - Benchmark: Caller Thread Latency", thread_count, num_iterations_per_thread,
                  MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  haclog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
