// Setup of benchmark_haclog_call_site_latency.cpp, see CMakeLists.txt
#define HACLOG_BENCH_LOGGER_NAME "     bench_logger - "
#include "../haclog_setup.h"

void bench_setup() { haclog_bench_setup("haclog_call_site_latency_percentile_linux_benchmark.log"); }
