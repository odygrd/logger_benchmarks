#pragma once

#include "bench_platform.h"

#include "haclog/haclog.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

/**
 * Writes the same pattern as the other libraries. haclog's default pattern also has the date and the
 * function name. haclog has no logger names: HACLOG_BENCH_LOGGER_NAME is the text in their place in
 * the latency benchmarks, and the throughput pattern has none.
 */
#ifndef HACLOG_BENCH_LOGGER_NAME
  #define HACLOG_BENCH_LOGGER_NAME " "
#endif

inline int haclog_bench_write_meta(haclog_handler_t* handler, haclog_meta_info_t* meta)
{
  char filename[256];
  haclog_path_basename(meta->loc->file, filename, sizeof(filename));

  std::tm t;
  gmtime_r(&meta->ts.tv_sec, &t);

  return handler->writev(handler, "%02d:%02d:%02d.%09d [%llu] %s:%u %s" HACLOG_BENCH_LOGGER_NAME, t.tm_hour,
                         t.tm_min, t.tm_sec, static_cast<int>(meta->ts.tv_nsec), static_cast<unsigned long long>(meta->tid),
                         filename, static_cast<unsigned int>(meta->loc->line), haclog_level_to_str(meta->loc->level));
}

/**
 * Starts the backend on CPU 5 with one file handler. Every thread that logs gets haclog's default
 * buffer of 1 MiB, and blocks when it is full. haclog has no way to stop the backend or to change how
 * long it sleeps when it is idle.
 */
inline void haclog_bench_setup(char const* log_file)
{
  std::remove(log_file);

  // Used by the backend until the process exits
  static haclog_file_handler_t handler;
  if (haclog_file_handler_init(&handler, log_file, "wb") != 0)
  {
    std::abort();
  }

  haclog_handler_set_level(&handler.base, HACLOG_LEVEL_INFO);
  haclog_handler_set_fn_write_meta(&handler.base, haclog_bench_write_meta);
  haclog_context_add_handler(&handler.base);

  haclog_context_set_before_run_cb([]() { set_thread_affinity(5); });
  haclog_backend_run();

  // wait for the backend thread to start
  std::this_thread::sleep_for(std::chrono::seconds(1));
}
