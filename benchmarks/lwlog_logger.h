#pragma once

#if defined(_MSC_VER)
  // MSVC defines ATOMIC_FLAG_INIT as {}, and lwlog's std::atomic_flag{ ATOMIC_FLAG_INIT } does not compile with
  // it. Empty, it value-initialises the flag, which clears it
  #include <atomic>
  #undef ATOMIC_FLAG_INIT
  #define ATOMIC_FLAG_INIT
#endif

#include "lwlog.h"

#include <cstdint>

/**
 * lwlog::async_file_logger_mt, which has the default queue of 1,024 records and blocks when it is
 * full, with two changes:
 * - Larger limits. The defaults allow four arguments of up to 63 characters: the multi_str payload
 *   has six arguments, and many_sites has strings of 64 characters.
 * - The backend thread runs on CPU 5. On Windows bench_cpu() maps the CPU numbers at run time, so
 *   the benchmarks call pin_other_threads_on_windows() instead.
 */
using LwlogBufferLimits =
  lwlog::memory_buffer_limits<lwlog::pattern_limit<512>, lwlog::message_limit<256>, lwlog::argument_limit<128>,
                              lwlog::arg_count_limit<6>, lwlog::default_padding_limit, lwlog::default_conv_limit>;

#if defined(_WIN32)
inline constexpr std::uint64_t lwlog_backend_affinity = lwlog::default_thread_affinity;
#else
inline constexpr std::uint64_t lwlog_backend_affinity = std::uint64_t{1} << 5;
#endif

using LwlogLogger =
  lwlog::logger<LwlogBufferLimits,
                lwlog::asynchronous_policy<lwlog::default_overflow_policy, lwlog::default_async_queue_size, lwlog_backend_affinity>,
                lwlog::default_flush_policy, lwlog::multi_threaded_policy, lwlog::sinks::file_sink>;
