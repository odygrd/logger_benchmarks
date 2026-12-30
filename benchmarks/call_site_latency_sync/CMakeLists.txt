# The call site latency of the libraries' synchronous loggers, whose log calls write the message to the
# file themselves. The harness and the log statements are those of ../call_site_latency, and each library
# has its own setup file here. Targets are named benchmark_<library>_sync_call_site_latency_<payload>_<scenario>.
#
# Every message is handed to the operating system before the call returns. With BUFFERED the library is also
# built as benchmark_<library>_sync_buffered_call_site_latency_<payload>_<scenario>, with its default of
# collecting messages in a buffer.
#
# add_sync_call_site_latency_benchmark(<library> [BUFFERED] LIBRARIES <libs...>)
function(add_sync_call_site_latency_benchmark LIBRARY)
  cmake_parse_arguments(ARG "BUFFERED" "" "LIBRARIES" ${ARGN})

  set(BENCHMARK_ARGUMENTS
    SOURCE ../call_site_latency/benchmark_${LIBRARY}_call_site_latency.cpp
    SETUP benchmark_${LIBRARY}_sync_call_site_latency_setup.cpp
    LIBRARIES ${ARG_LIBRARIES}
    PAYLOADS int_int_double int_int_largestr multi_str
    SCENARIOS burst single
    DEFINITIONS BENCH_SYNCHRONOUS)

  add_call_site_latency_benchmark(${LIBRARY}_sync ${BENCHMARK_ARGUMENTS})

  if (ARG_BUFFERED)
    add_call_site_latency_benchmark(${LIBRARY}_sync_buffered ${BENCHMARK_ARGUMENTS} BENCH_SYNC_BUFFERED)
  endif ()
endfunction()

add_sync_call_site_latency_benchmark(boost_log BUFFERED LIBRARIES boost_log Threads::Threads)
add_sync_call_site_latency_benchmark(bqlog LIBRARIES bqlog Threads::Threads)
add_sync_call_site_latency_benchmark(cpplogging BUFFERED LIBRARIES cpplogging)
add_sync_call_site_latency_benchmark(lwlog LIBRARIES lwlog)
add_sync_call_site_latency_benchmark(quill LIBRARIES quill)
add_sync_call_site_latency_benchmark(spdlog BUFFERED LIBRARIES spdlog Threads::Threads)
