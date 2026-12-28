// Setup in benchmark_g3log_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include "g3log/g3log.hpp"

#include <string>
#include <string_view>

// Starts the backend
void bench_setup();

// Stops the backend
void bench_teardown();

/***/
void g3log_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bench_setup();

  // Define a logging lambda
#if defined(BENCH_MANY_SITES)
  #define BENCH_STREAM LOG(INFO)
  #define BENCH_VIEW(s) std::string_view{s}
  #include "many_sites.inc"
  #undef BENCH_VIEW
  #undef BENCH_STREAM
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d) {
    LOG(INFO) << "Logging int: " << i << ", int: " << j << ", double: " << d;
  };
#elif defined(BENCH_INT_INT_LARGESTR)
    auto log_func = [](uint64_t i, uint64_t j, std::string const& s) {
    LOG(INFO) << "Logging int: " << i << ", int: " << j << ", string: " << s;
  };
#elif defined(BENCH_MULTI_STR)
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev) {
    LOG(INFO) << "req=" << (ev.req_id + i + j) << " latency=" << ev.latency_ms << "ms endpoint=" << ev.endpoint
              << " trace=" << ev.trace_id << " region=" << std::string_view{ev.region_owner}
              << " status=" << ev.status;
  };
#endif

  auto on_start = []()
  {
    LOG(INFO) << "Warm up";
    std::this_thread::sleep_for(std::chrono::seconds{1});
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: G3Log - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }

  bench_teardown();
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  g3log_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
