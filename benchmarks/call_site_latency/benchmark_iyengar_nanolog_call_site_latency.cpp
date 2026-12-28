// Setup in benchmark_iyengar_nanolog_call_site_latency_setup.cpp, see CMakeLists.txt
#include "call_site_latency_bench.h"

#include "Iyengar_NanoLog/NanoLog.hpp"

#include <string>

// Starts the backend
void bench_setup();

/***/
void iyengar_nanoLog_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  bench_setup();

#if defined(BENCH_MANY_SITES)
  #define BENCH_STREAM LOG_INFO
  #define BENCH_VIEW(s) (s)
  #include "many_sites.inc"
  #undef BENCH_VIEW
  #undef BENCH_STREAM
#elif defined(BENCH_SCENARIO_DISABLED)
  // A statement below the logger's level
  // Iyengar NanoLog has no debug level: log at INFO with the level set to WARN
  auto log_func = [](uint64_t i, uint64_t j, double const& d){
    LOG_INFO << "Logging int: " << i << ", int: " << j << ", double: " << BENCH_DISABLED_ARG(d);
  };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d){
    LOG_INFO << "Logging int: " << i << ", int: " << j << ", double: " << d;
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::string const& s){
    LOG_INFO << "Logging int: " << i << ", int: " << j << ", string: " << s;
  };
#elif defined(BENCH_MULTI_STR)
  // Iyengar NanoLog has no std::string_view: the std::string_view argument is the string it views
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev){
    LOG_INFO << "req=" << (ev.req_id + i + j) << " latency=" << ev.latency_ms << "ms endpoint=" << ev.endpoint
             << " trace=" << ev.trace_id << " region=" << ev.region_owner << " status=" << ev.status;
  };
#endif

  auto on_start = []()
  {
    LOG_INFO << "Warm up";
    std::this_thread::sleep_for(std::chrono::seconds{1});
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: Iyengar NanoLog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  iyengar_nanoLog_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
