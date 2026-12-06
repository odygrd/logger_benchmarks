#include "call_site_latency_bench.h"

#include "g3log/g3log.hpp"
#include "g3log/logworker.hpp"

#include <string>
#include <string_view>

/***/
void g3log_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
  std::remove("g3log_call_site_latency_percentile_linux_benchmark.log");

  // g3log does not expose its worker thread handle. Pin this thread before
  // creating the worker so the worker inherits the backend CPU.
  set_thread_affinity(5);
  auto worker = g3::LogWorker::createLogWorker();
  auto handle = worker->addDefaultLogger("g2log_logger", "./");
  g3::initializeLogging(worker.get());
  pin_other_threads_on_windows(5);

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));

  // Define a logging lambda
#ifdef BENCH_INT_INT_DOUBLE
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
}

/***/
int main(int argc, char* argv[]) { g3log_benchmark(THREAD_LIST_COUNT, ITERATIONS); }
