// Setup of ../call_site_latency/benchmark_spdlog_call_site_latency.cpp with a synchronous logger
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/spdlog.h"

#include <memory>
#include <utility>

std::shared_ptr<spdlog::logger> bench_setup()
{
  spdlog::set_automatic_registration(false);

  constexpr bool truncate = true;
  auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
    "benchmark_spdlog_sync_call_site_latency.log", truncate);
  auto logger = std::make_shared<spdlog::logger>("bench_logger", std::move(sink));
  logger->set_pattern("%T.%F [%t] %s:%# %l %v");

#ifndef BENCH_SYNC_BUFFERED
  logger->flush_on(spdlog::level::trace);
#endif

  return logger;
}
