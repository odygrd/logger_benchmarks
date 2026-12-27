#include "../haclog_setup.h"

#include <array>
#include <chrono>
#include <filesystem>
#include <thread>

#include "utils.h"

/**
 * haclog has no flush of all threads and no way to stop its backend. The backend moves the read position of a
 * thread's buffer before it writes the message, so an empty buffer alone does not mean that its last message
 * is in the file:
 * - wait until the backend has read every producer's buffer
 * - log one more message from this thread and wait for it with haclog_thread_context_cleanup(), which returns
 *   after the backend has written it. The backend is one thread, so by then it has written the others too.
 */
int main()
{
  set_thread_affinity(1);

  std::filesystem::path log_file{"benchmark_haclog_backend_total_time.log"};
  haclog_bench_setup(log_file.string().c_str());

  HACLOG_INFO("Warm up");
  std::this_thread::sleep_for(std::chrono::seconds{1});

  // start counting the time until backend worker finishes
  // 256 distinct statements in a fixed pseudo-random order, see many_statements.h
  #define BENCH_LOG(...) HACLOG_INFO(__VA_ARGS__)
  auto log_statement = [&](size_t iteration)
  {
  #include "many_statements/printf.inc"
  };

  std::array<haclog_bytes_buffer_t*, BENCH_THROUGHPUT_THREADS> buffers{};

  // Each producer logs a warm-up line first, so its per-thread state is created before timing. The buffers stay
  // valid: a thread that exits without haclog_thread_context_cleanup() leaves its buffer to the backend
  auto on_producer_start = [&](size_t thread_index)
  {
    HACLOG_INFO("Warm up");
    buffers[thread_index] = haclog_thread_context_get()->bytes_buf;
  };

  ProducerTimes const times = run_producers(on_producer_start, log_statement);

  for (haclog_bytes_buffer_t* buffer : buffers)
  {
    haclog_bytes_buffer_join(buffer);
  }

  HACLOG_ERROR("End");
  haclog_thread_context_cleanup();

  auto const end_time = std::chrono::steady_clock::now();
  print_throughput(times, end_time, static_cast<double>(std::filesystem::file_size(log_file)) / (1024 * 1024));
}
