## Single Call

### Logging Numbers

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [XTR](https://github.com/choll/xtr)                                       |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  30.1  |  30.1  |  30.1  |  40.1  |  40.1  |  40.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             | 120.2  | 130.2  | 130.2  | 130.2  | 130.2  | 200.4  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  70.1  |  70.1  | 150.3  | 150.3  | 150.3  | 661.2  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     |  30.1  | 130.2  | 160.3  | 160.3  | 160.3  | 200.4  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 220.4  | 220.4  | 320.6  | 661.2  | 911.7  | 1522.9 |
| [spdlog](https://github.com/gabime/spdlog)                                | 440.8  | 470.9  | 541.0  | 581.1  | 711.3  | 741.4  |
| [g3log](https://github.com/KjellKod/g3log)                                | 1001.9 | 1042.0 | 1072.0 | 1092.1 | 1202.3 | 1272.4 |
| [Boost.Log](https://www.boost.org)                                        | 1092.1 | 1112.1 | 1122.1 | 1182.2 | 1272.4 | 1352.5 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [XTR](https://github.com/choll/xtr)                                       |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  30.1  |  30.1  |  30.1  |  40.1  |  40.1  |  40.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             | 140.3  | 150.3  | 160.3  | 160.3  | 160.3  | 220.4  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  90.2  | 100.2  | 160.3  | 190.4  | 230.4  | 731.4  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     |  60.1  | 200.4  | 270.5  | 300.6  | 330.6  | 370.7  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 300.6  | 370.7  | 681.3  | 811.5  | 1011.9 | 1723.2 |
| [g3log](https://github.com/KjellKod/g3log)                                | 1062.0 | 1212.3 | 1593.0 | 2023.8 | 2514.7 | 3105.8 |
| [Boost.Log](https://www.boost.org)                                        | 1452.7 | 1562.9 | 1683.2 | 1793.4 | 2534.8 | 3155.9 |
| [spdlog](https://github.com/gabime/spdlog)                                | 981.8  | 1272.4 | 1783.4 | 2073.9 | 2524.7 | 3135.9 |

### Logging Large Strings

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [XTR](https://github.com/choll/xtr)                                       |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  20.0  |  30.1  |  30.1  |  40.1  |  40.1  |  50.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             | 120.2  | 130.2  | 130.2  | 130.2  | 130.2  | 190.4  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  60.1  |  70.1  | 140.3  | 150.3  | 150.3  | 641.2  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     | 120.2  | 160.3  | 240.5  | 270.5  | 310.6  | 360.7  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 210.4  | 210.4  | 310.6  | 691.3  | 941.8  | 1532.9 |
| [spdlog](https://github.com/gabime/spdlog)                                | 410.8  | 440.8  | 511.0  | 531.0  | 591.1  | 751.4  |
| [g3log](https://github.com/KjellKod/g3log)                                | 831.6  | 841.6  | 871.6  | 921.7  | 1021.9 | 1062.0 |
| [Boost.Log](https://www.boost.org)                                        | 1021.9 | 1062.0 | 1092.1 | 1122.1 | 1162.2 | 1222.3 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [XTR](https://github.com/choll/xtr)                                       |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  50.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  30.1  |  30.1  |  30.1  |  40.1  |  40.1  |  50.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             | 130.2  | 150.3  | 160.3  | 160.3  | 160.3  | 210.4  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  90.2  | 100.2  | 170.3  | 200.4  | 230.4  | 771.4  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     | 160.3  | 260.5  | 310.6  | 330.6  | 370.7  | 430.8  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 300.6  | 340.6  | 430.8  | 661.2  | 891.7  | 1583.0 |
| [g3log](https://github.com/KjellKod/g3log)                                | 851.6  | 991.9  | 1322.5 | 1783.4 | 2314.3 | 2875.4 |
| [Boost.Log](https://www.boost.org)                                        | 1322.5 | 1442.7 | 1573.0 | 1703.2 | 2454.6 | 3045.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 961.8  | 1242.3 | 1743.3 | 2023.8 | 2444.6 | 3045.7 |

### Logging Complex Types

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  50.1  |  50.1  |  50.1  |  60.1  |  60.1  |  70.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  50.1  |  50.1  |  50.1  |  60.1  |  60.1  |  70.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  50.1  |  50.1  |  60.1  |  60.1  |  60.1  |  70.1  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  90.2  |  90.2  | 170.3  | 170.3  | 180.3  | 240.5  |
| [XTR](https://github.com/choll/xtr)                                       | 320.6  | 350.7  | 370.7  | 390.7  | 410.8  | 440.8  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               | 320.6  | 350.7  | 370.7  | 390.7  | 420.8  | 440.8  |
| [Boost.Log](https://www.boost.org)                                        | 1532.9 | 1552.9 | 1583.0 | 1653.1 | 1723.2 | 1803.4 |
| [spdlog](https://github.com/gabime/spdlog)                                | 4197.9 | 4248.0 | 4308.1 | 4378.2 | 4488.4 | 4568.6 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  50.1  |  50.1  |  60.1  |  60.1  |  70.1  |  80.2  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  50.1  |  50.1  |  60.1  |  60.1  |  80.2  | 100.2  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  50.1  |  50.1  |  60.1  |  60.1  |  80.2  | 100.2  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     | 110.2  | 120.2  | 170.3  | 210.4  | 250.5  | 270.5  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               | 310.6  | 330.6  | 350.7  | 370.7  | 400.8  | 440.8  |
| [XTR](https://github.com/choll/xtr)                                       | 310.6  | 330.6  | 360.7  | 370.7  | 400.8  | 430.8  |
| [Boost.Log](https://www.boost.org)                                        | 1833.4 | 1953.7 | 2104.0 | 2254.2 | 3035.7 | 3626.8 |
| [spdlog](https://github.com/gabime/spdlog)                                | 4588.6 | 4839.1 | 5350.1 | 5610.5 | 6031.3 | 6572.3 |

## Burst of 20 Calls

### Logging Numbers

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  7.5   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [XTR](https://github.com/choll/xtr)                                       |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |  15.0  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  12.5  |  12.5  |  13.0  |  13.0  |  13.0  |  16.5  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     |  16.0  |  16.5  |  17.5  |  17.5  |  18.5  |  20.5  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  37.6  |  40.1  |  42.1  |  43.6  |  65.1  |  86.7  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  |  76.6  |  86.2  |  96.7  | 106.7  | 131.2  | 152.3  |
| [spdlog](https://github.com/gabime/spdlog)                                | 196.9  | 221.9  | 238.4  | 248.5  | 287.0  | 330.6  |
| [g3log](https://github.com/KjellKod/g3log)                                | 649.2  | 672.8  | 702.8  | 728.4  | 784.0  | 1044.5 |
| [Boost.Log](https://www.boost.org)                                        | 838.1  | 866.6  | 890.2  | 903.7  | 930.7  | 955.3  |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |  9.0   |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |  17.0  |
| [XTR](https://github.com/choll/xtr)                                       |  8.0   |  8.0   |  8.5   |  8.5   |  9.0   |  9.0   |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  12.5  |  13.0  |  13.0  |  13.0  |  13.5  |  17.5  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  39.1  |  41.6  |  44.1  |  46.1  |  71.6  |  95.7  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     | 109.7  | 114.7  | 118.7  | 121.2  | 125.7  | 131.7  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 121.2  | 172.8  | 218.9  | 228.4  | 266.5  | 561.6  |
| [spdlog](https://github.com/gabime/spdlog)                                | 548.5  | 596.1  | 635.7  | 659.7  | 702.3  | 752.4  |
| [g3log](https://github.com/KjellKod/g3log)                                | 728.4  | 788.5  | 846.6  | 883.2  | 961.3  | 1161.7 |
| [Boost.Log](https://www.boost.org)                                        | 945.3  | 979.3  | 1011.4 | 1030.9 | 1073.0 | 1122.6 |

### Logging Large Strings

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  7.5   |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  9.0   |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  7.5   |  8.0   |  8.0   |  8.0   |  8.0   |  9.0   |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  8.0   |  8.0   |  8.0   |  8.0   |  8.0   |  9.0   |
| [XTR](https://github.com/choll/xtr)                                       |  7.5   |  8.0   |  8.0   |  8.5   |  9.0   |  9.0   |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  8.0   |  8.0   |  8.5   |  8.5   |  10.0  |  16.0  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  13.0  |  13.0  |  13.0  |  13.5  |  14.5  |  17.5  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  37.6  |  40.1  |  42.6  |  44.1  |  66.6  |  89.7  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     |  45.1  |  49.6  |  53.6  |  55.6  |  59.6  |  61.6  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  |  78.1  |  88.2  |  98.2  | 108.7  | 133.3  | 153.8  |
| [spdlog](https://github.com/gabime/spdlog)                                | 187.4  | 204.9  | 217.4  | 224.9  | 242.0  | 292.0  |
| [g3log](https://github.com/KjellKod/g3log)                                | 430.3  | 450.3  | 471.9  | 492.4  | 559.6  | 640.2  |
| [Boost.Log](https://www.boost.org)                                        | 692.8  | 714.8  | 734.9  | 747.9  | 773.5  | 840.1  |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  8.0   |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  8.0   |  8.0   |  8.0   |  8.0   |  9.0   |  9.0   |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  8.0   |  8.0   |  8.0   |  8.5   |  9.0   |  9.0   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  8.0   |  8.0   |  8.5   |  8.5   |  9.0   |  9.5   |
| [XTR](https://github.com/choll/xtr)                                       |  8.0   |  8.5   |  9.0   |  9.0   |  9.0   |  9.5   |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  8.0   |  8.5   |  9.0   |  9.0   |  10.0  |  17.0  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  13.0  |  13.5  |  14.0  |  14.0  |  14.5  |  17.0  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  40.1  |  42.6  |  45.1  |  47.1  |  69.1  |  90.2  |
| [Reckless](https://github.com/mattiasflodin/reckless)                     | 112.7  | 122.7  | 131.7  | 137.8  | 149.8  | 165.3  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 141.8  | 217.9  | 230.9  | 254.5  | 303.1  | 604.1  |
| [spdlog](https://github.com/gabime/spdlog)                                | 546.0  | 592.1  | 630.7  | 653.7  | 695.8  | 739.9  |
| [g3log](https://github.com/KjellKod/g3log)                                | 601.1  | 662.7  | 718.9  | 753.9  | 819.0  | 921.7  |
| [Boost.Log](https://www.boost.org)                                        | 844.6  | 874.1  | 903.2  | 920.7  | 958.8  | 1004.4 |

### Logging Complex Types

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  26.0  |  27.1  |  27.6  |  28.1  |  28.6  |  29.6  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  26.5  |  27.6  |  28.1  |  28.6  |  29.1  |  30.6  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  27.1  |  27.6  |  28.6  |  29.1  |  30.1  |  30.6  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  55.6  |  57.1  |  60.1  |  62.1  |  68.1  |  75.6  |
| [XTR](https://github.com/choll/xtr)                                       | 301.6  | 312.6  | 325.1  | 334.6  | 359.2  | 390.2  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               | 309.1  | 320.6  | 331.1  | 338.6  | 363.7  | 391.2  |
| [Boost.Log](https://www.boost.org)                                        | 1497.8 | 1535.4 | 1573.5 | 1598.5 | 1649.6 | 1718.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 4137.8 | 4177.3 | 4213.4 | 4237.5 | 4285.1 | 4348.2 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  26.5  |  27.6  |  28.1  |  28.6  |  29.6  |  31.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  27.1  |  28.1  |  28.6  |  29.1  |  30.1  |  31.6  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  27.1  |  28.1  |  29.1  |  29.6  |  30.6  |  31.6  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  53.6  |  55.6  |  57.1  |  58.6  |  69.6  |  76.6  |
| [XTR](https://github.com/choll/xtr)                                       | 257.0  | 270.5  | 296.6  | 310.1  | 335.6  | 372.7  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               | 269.5  | 280.0  | 303.6  | 317.6  | 345.1  | 383.2  |
| [Boost.Log](https://www.boost.org)                                        | 1430.7 | 1473.3 | 1511.8 | 1534.4 | 1580.5 | 1643.1 |
| [spdlog](https://github.com/gabime/spdlog)                                | 4096.7 | 4142.8 | 4183.9 | 4208.4 | 4260.0 | 4327.6 |

## Cold Cache

### Logging Numbers

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [XTR](https://github.com/choll/xtr)                                       |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  30.1  |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  30.1  |  40.1  |  40.1  |  40.1  |  50.1  |  60.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  40.1  |  40.1  |  40.1  |  50.1  |  60.1  | 200.4  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  40.1  |  50.1  |  50.1  |  50.1  |  60.1  |  60.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  40.1  |  50.1  |  50.1  |  50.1  |  60.1  |  60.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  50.1  |  50.1  |  50.1  |  50.1  | 120.2  | 130.2  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  60.1  |  70.1  |  70.1  |  70.1  | 901.7  | 1302.4 |
| [Reckless](https://github.com/mattiasflodin/reckless)                     |  40.1  |  50.1  | 130.2  | 160.3  | 170.3  | 200.4  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 240.5  | 250.5  | 270.5  | 1042.0 | 1282.4 | 1923.6 |
| [spdlog](https://github.com/gabime/spdlog)                                | 551.0  | 591.1  | 621.2  | 641.2  | 711.3  | 821.5  |
| [g3log](https://github.com/KjellKod/g3log)                                | 1232.3 | 1272.4 | 1312.5 | 1342.5 | 1412.7 | 1482.8 |
| [Boost.Log](https://www.boost.org)                                        | 1342.5 | 1382.6 | 1412.7 | 1432.7 | 1472.8 | 1562.9 |

### Logging Large Strings

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [XTR](https://github.com/choll/xtr)                                       |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  40.1  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |  50.1  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  40.1  |  40.1  |  40.1  |  40.1  |  50.1  |  60.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  40.1  |  40.1  |  40.1  |  40.1  |  50.1  |  60.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  40.1  |  40.1  |  40.1  |  40.1  |  60.1  |  70.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  40.1  |  40.1  |  40.1  |  50.1  |  60.1  | 200.4  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  50.1  |  50.1  |  50.1  |  50.1  | 120.2  | 240.5  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  60.1  |  70.1  |  70.1  | 140.3  | 941.8  | 1332.5 |
| [Reckless](https://github.com/mattiasflodin/reckless)                     | 140.3  | 150.3  | 180.3  | 270.5  | 340.6  | 370.7  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  | 230.4  | 240.5  | 320.6  | 991.9  | 1252.4 | 1903.6 |
| [spdlog](https://github.com/gabime/spdlog)                                | 511.0  | 521.0  | 541.0  | 581.1  | 671.3  | 761.4  |
| [g3log](https://github.com/KjellKod/g3log)                                | 921.7  | 941.8  | 971.8  | 981.8  | 1072.0 | 1162.2 |
| [Boost.Log](https://www.boost.org)                                        | 1031.9 | 1062.0 | 1102.1 | 1142.1 | 1272.4 | 1312.5 |

### Logging Complex Types

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [Quill Bounded Dropping Queue](https://github.com/odygrd/quill)           |  60.1  |  60.1  |  70.1  |  80.2  |  90.2  | 100.2  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  60.1  |  60.1  |  70.1  |  80.2  |  90.2  | 110.2  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  60.1  |  60.1  |  70.1  |  80.2  |  90.2  | 110.2  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  90.2  | 100.2  | 160.3  | 170.3  | 230.4  | 1222.3 |
| [XTR](https://github.com/choll/xtr)                                       | 310.6  | 330.6  | 360.7  | 380.7  | 420.8  | 450.8  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               | 330.6  | 360.7  | 380.7  | 400.8  | 430.8  | 460.9  |
| [Boost.Log](https://www.boost.org)                                        | 1673.1 | 1693.2 | 1733.3 | 1763.3 | 1813.4 | 1873.5 |
| [spdlog](https://github.com/gabime/spdlog)                                | 4458.4 | 4498.5 | 4548.5 | 4598.6 | 4738.9 | 4849.1 |

## Disabled Statement

**Disabled Statement, Hot**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  0.2   |  0.2   |  0.2   |  0.2   |  0.3   |  0.3   |
| [XTR](https://github.com/choll/xtr)                                       |  0.4   |  0.4   |  0.4   |  0.4   |  0.4   |  0.4   |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  |  0.9   |  0.9   |  0.9   |  0.9   |  0.9   |  0.9   |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  0.9   |  0.9   |  0.9   |  0.9   |  1.0   |  1.0   |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.1   |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  2.5   |  2.5   |  2.5   |  2.5   |  2.5   |  2.5   |
| [spdlog](https://github.com/gabime/spdlog)                                |  4.8   |  4.8   |  4.8   |  4.9   |  4.9   |  4.9   |
| [Boost.Log](https://www.boost.org)                                        |  38.9  |  38.9  |  38.9  |  38.9  |  38.9  |  39.0  |

**Disabled Statement, Cold**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [Timer only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  10.0  |  20.0  |  20.0  |  20.0  |  20.0  |  20.0  |
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  |  20.0  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [XTR](https://github.com/choll/xtr)                                       |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |  30.1  |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |
| [spdlog](https://github.com/gabime/spdlog)                                |  30.1  |  40.1  |  40.1  |  40.1  |  40.1  |  40.1  |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  40.1  |  40.1  |  50.1  |  50.1  |  50.1  |  50.1  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  40.1  |  40.1  |  50.1  |  50.1  |  50.1  |  50.1  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  40.1  |  50.1  |  50.1  |  50.1  |  50.1  |  50.1  |
| [Boost.Log](https://www.boost.org)                                        | 150.3  | 150.3  | 150.3  | 160.3  | 170.3  | 170.3  |

**Disabled Statement, Expensive Argument**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |  Argument |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|:---------:|
| [fmtlog](https://github.com/MengRao/fmtlog)                               |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  skipped  |
| [Quill Unbounded Queue](https://github.com/odygrd/quill)                  |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  0.2   |  skipped  |
| [XTR](https://github.com/choll/xtr)                                       |  0.4   |  0.4   |  0.4   |  0.4   |  0.4   |  0.4   |  skipped  |
| [MS BinLog](https://github.com/Morgan-Stanley/binlog)                     |  0.7   |  0.7   |  0.7   |  0.8   |  0.8   |  0.8   |  skipped  |
| [Iyengar NanoLog](https://github.com/Iyengar111/NanoLog)                  |  0.9   |  0.9   |  0.9   |  0.9   |  0.9   |  0.9   |  skipped  |
| [PlatformLab NanoLog](https://github.com/PlatformLab/NanoLog)             |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  1.0   |  skipped  |
| [Boost.Log](https://www.boost.org)                                        |  38.8  |  38.8  |  38.9  |  38.9  |  38.9  |  38.9  |  skipped  |
| [Argument only (no logging)](https://github.com/odygrd/logger_benchmarks/blob/master/benchmarks/call_site_latency/benchmark_timer_only_call_site_latency.cpp) |  70.3  |  70.3  |  70.3  |  70.3  |  70.3  |  70.3  | evaluated |
| [spdlog](https://github.com/gabime/spdlog)                                |  70.3  |  70.3  |  70.3  |  70.3  |  70.3  |  70.4  | evaluated |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                |  70.4  |  70.4  |  70.4  |  70.4  |  70.4  |  70.4  | evaluated |
| [BqLog](https://github.com/Tencent/BqLog)                                 |  72.2  |  72.2  |  72.2  |  72.2  |  72.2  |  72.3  | evaluated |

## Throughput

**1 Producer Thread**

| Library                                                                    | million msg/second | elapsed time | producers done |
|----------------------------------------------------------------------------|:------------------:|:------------:|:--------------:|
| [MS BinLog (binary log)](https://github.com/Morgan-Stanley/binlog)         |       27.48        |    145 ms    |     145 ms     |
| [PlatformLab NanoLog (binary log)](https://github.com/PlatformLab/NanoLog) |       27.14        |    147 ms    |     146 ms     |
| [BqLog (binary log)](https://github.com/Tencent/BqLog)                     |       19.45        |    205 ms    |     205 ms     |
| [XTR](https://github.com/choll/xtr)                                        |       10.32        |    387 ms    |     386 ms     |
| [BqLog](https://github.com/Tencent/BqLog)                                  |        9.46        |    422 ms    |     422 ms     |
| [Quill](https://github.com/odygrd/quill)                                   |        8.51        |    470 ms    |     101 ms     |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                 |        7.37        |    542 ms    |     129 ms     |
| [spdlog](https://github.com/gabime/spdlog)                                 |        4.93        |    812 ms    |     812 ms     |
| [fmtlog](https://github.com/MengRao/fmtlog)                                |        4.38        |    912 ms    |     906 ms     |
| [Reckless](https://github.com/mattiasflodin/reckless)                      |        3.71        |   1079 ms    |    1079 ms     |
| [Boost.Log](https://www.boost.org)                                         |        1.23        |   3260 ms    |    3260 ms     |

**4 Producer Threads**

| Library                                                                    | million msg/second | elapsed time | producers done |
|----------------------------------------------------------------------------|:------------------:|:------------:|:--------------:|
| [MS BinLog (binary log)](https://github.com/Morgan-Stanley/binlog)         |       145.02       |    27 ms     |     27 ms      |
| [PlatformLab NanoLog (binary log)](https://github.com/PlatformLab/NanoLog) |       26.89        |    148 ms    |     147 ms     |
| [BqLog (binary log)](https://github.com/Tencent/BqLog)                     |       20.23        |    197 ms    |     197 ms     |
| [XTR](https://github.com/choll/xtr)                                        |       10.26        |    389 ms    |     389 ms     |
| [BqLog](https://github.com/Tencent/BqLog)                                  |        9.42        |    424 ms    |     424 ms     |
| [Quill](https://github.com/odygrd/quill)                                   |        7.74        |    516 ms    |     27 ms      |
| [Quill - Macro Free Mode](https://github.com/odygrd/quill)                 |        5.50        |    726 ms    |     36 ms      |
| [fmtlog](https://github.com/MengRao/fmtlog)                                |        4.21        |    951 ms    |     926 ms     |
| [Reckless](https://github.com/mattiasflodin/reckless)                      |        3.60        |   1112 ms    |    1112 ms     |
| [spdlog](https://github.com/gabime/spdlog)                                 |        1.97        |   2025 ms    |    2024 ms     |
| [Boost.Log](https://www.boost.org)                                         |        1.27        |   3150 ms    |    1118 ms     |

