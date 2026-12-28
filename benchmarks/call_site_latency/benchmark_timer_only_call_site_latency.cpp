#include "call_site_latency_bench.h"

#include <cstdint>
#include <string>
#include <vector>

/**
 * The measurement floor: the same harness, schedule and payloads as every library, with a call that only stores its
 * arguments, to a volatile on the calling thread's own stack, instead of logging them. Its numbers are the cost of
 * timing a sample, which is part of every library's numbers too. Each thread stores to its own stack, so the threads
 * share no cache line.
 */
void timer_only_benchmark(std::vector<int32_t> thread_count_array, size_t num_iterations_per_thread)
{
#if defined(BENCH_MANY_SITES)
  #define BENCH_TIMER_ONLY
  #include "many_sites.inc"
  #undef BENCH_TIMER_ONLY
#elif defined(BENCH_DISABLED_EXPENSIVE_ARG)
  // The reference of the disabled argument scenario: the argument is computed on every call
  auto log_func = [](uint64_t i, uint64_t j, double const& d)
  {
    [[maybe_unused]] volatile uintptr_t sink =
      static_cast<uintptr_t>(i + j) + static_cast<uintptr_t>(bench_expensive_argument(d));
  };
#else
  auto log_func = [](uint64_t i, uint64_t j, auto const& v)
  { [[maybe_unused]] volatile uintptr_t sink = static_cast<uintptr_t>(i + j) + reinterpret_cast<uintptr_t>(&v); };
#endif

  auto on_start = []() {};
  auto on_exit = []() {};

  for (auto thread_count : thread_count_array)
  {
    run_benchmark("Logger: Timer only - Benchmark: Caller Thread Latency", thread_count,
                  num_iterations_per_thread, MESSAGES_PER_ITERATION, on_start, log_func, on_exit);
  }
}

/***/
int main(int argc, char* argv[])
{
  // The main thread shares the first caller's CPU, and creates the logger on it
  set_thread_affinity(1);
  timer_only_benchmark(THREAD_LIST_COUNT, ITERATIONS);
}
