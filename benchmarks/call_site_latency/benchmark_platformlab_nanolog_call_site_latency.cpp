#include "call_site_latency_bench.h"

#include "platformlab_nanolog/runtime/NanoLogCpp17.h"

#include <string>

/***/
void platformlab_nanolog(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  std::remove("platformlab_nanolog_call_site_latency_percentile_linux_benchmark.log");

  // setLogFile restarts NanoLog's worker. Pin this thread first so the new
  // worker inherits the backend CPU.
  set_thread_affinity(5);
  NanoLog::setLogFile("platformlab_nanolog_call_site_latency_percentile_linux_benchmark.log");

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_SCENARIO_DISABLED
  // A statement below the logger's level
  NanoLog::setLogLevel(NanoLog::NOTICE);
  auto log_func = [](uint64_t i, uint64_t j, double const& d) {
    NANO_LOG(DEBUG, "Logging int: %lu, int: %lu, double: %f", i, j, BENCH_DISABLED_ARG(d));
  };
#elif defined(BENCH_INT_INT_DOUBLE)
  auto log_func = [](uint64_t i, uint64_t j, double d) {
    NANO_LOG(NOTICE, "Logging int: %lu, int: %lu, double: %f", i, j, d);
  };
#elif defined(BENCH_INT_INT_LARGESTR)
  auto log_func = [](uint64_t i, uint64_t j, std::string const& s) {
    NANO_LOG(NOTICE, "Logging int: %lu, int: %lu, string: %s", i, j, s.data());
  };
#elif defined(BENCH_MULTI_STR)
  // NanoLog takes C strings only: the std::string_view argument is the string it views
  auto log_func = [](uint64_t i, uint64_t j, BenchMultiStr const& ev) {
    NANO_LOG(NOTICE, "req=%lu latency=%.3fms endpoint=%s trace=%s region=%s status=%s",
             ev.req_id + i + j, ev.latency_ms, ev.endpoint.c_str(), ev.trace_id.c_str(),
             ev.region_owner.c_str(), ev.status);
  };
#endif

  auto on_start = []()
  {
    NANO_LOG(NOTICE, "Warm up");
    NanoLog::sync();
  };

  auto on_exit = []() {};

  // Run the benchmark for n threads
  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: PlatformLab NanoLog - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}

/***/
int main(int argc, char* argv[]) { platformlab_nanolog(THREAD_LIST_COUNT, ITERATIONS); }
