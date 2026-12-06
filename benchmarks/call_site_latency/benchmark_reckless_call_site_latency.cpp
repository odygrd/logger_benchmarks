#include "call_site_latency_bench.h"

#include "reckless/file_writer.hpp"
#include "reckless/severity_log.hpp"

#include <string>

/***/
void reckless_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  std::remove("reckless_call_site_latency_percentile_linux_benchmark.log");

  using log_t = reckless::severity_log<reckless::indent<4>, ' ', reckless::severity_field, reckless::timestamp_field>;
  reckless::file_writer writer("reckless_call_site_latency_percentile_linux_benchmark.log");
  // Reckless's default buffer sizes
  log_t g_log(&writer);
  g_log.permanent_error_policy(reckless::error_policy::block);
  g_log.temporary_error_policy(reckless::error_policy::block);

  set_pthread_affinity(g_log.worker_thread().native_handle(), 5);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

#ifdef BENCH_INT_INT_DOUBLE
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
}

/***/
int main(int argc, char* argv[]) { reckless_benchmark(THREAD_LIST_COUNT, ITERATIONS); }
