# The throughput of the libraries' synchronous loggers, with the messages of ../backend_total_time. Each is built
# twice: BENCHMARK_<library>_throughput_sync with one producer thread, and BENCHMARK_<library>_throughput_sync_4_threads
# with four.
#
# Every message is handed to the operating system before the call returns. With BUFFERED the library is also built as
# BENCHMARK_<library>_throughput_sync_buffered, with its default of collecting messages in a buffer.
#
# add_sync_throughput_benchmark(<library> [BUFFERED] [ONE_THREAD] LIBRARIES <libs...>)
function(add_sync_throughput_benchmark LIBRARY)
  cmake_parse_arguments(ARG "BUFFERED;ONE_THREAD" "" "LIBRARIES" ${ARGN})

  set(BENCHMARK_NAME BENCHMARK_${LIBRARY}_throughput_sync)
  set(TARGETS ${BENCHMARK_NAME})
  if (NOT ARG_ONE_THREAD)
    list(APPEND TARGETS ${BENCHMARK_NAME}_4_threads)
  endif ()
  if (ARG_BUFFERED)
    list(APPEND TARGETS ${BENCHMARK_NAME}_buffered ${BENCHMARK_NAME}_buffered_4_threads)
  endif ()

  foreach (TARGET_NAME IN LISTS TARGETS)
    add_executable(${TARGET_NAME} ${LIBRARY}_throughput_sync.cpp)
    target_compile_definitions(${TARGET_NAME} PRIVATE BENCH_SYNCHRONOUS)
    target_link_libraries(${TARGET_NAME} ${ARG_LIBRARIES})

    if (TARGET_NAME MATCHES "_buffered")
      target_compile_definitions(${TARGET_NAME} PRIVATE BENCH_SYNC_BUFFERED)
    endif ()
    if (TARGET_NAME MATCHES "_4_threads$")
      target_compile_definitions(${TARGET_NAME} PRIVATE BENCH_THROUGHPUT_THREADS=4)
    endif ()
  endforeach ()
endfunction()

add_sync_throughput_benchmark(boost_log BUFFERED LIBRARIES boost_log)
add_sync_throughput_benchmark(bqlog LIBRARIES bqlog)
add_sync_throughput_benchmark(cpplogging BUFFERED LIBRARIES cpplogging)
# With several threads lwlog's synchronous logger crashes: they share its message buffer without a lock
add_sync_throughput_benchmark(lwlog ONE_THREAD LIBRARIES lwlog)
add_sync_throughput_benchmark(quill LIBRARIES quill)
add_sync_throughput_benchmark(spdlog BUFFERED LIBRARIES spdlog Threads::Threads)
