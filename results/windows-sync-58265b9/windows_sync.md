## Single Call

### Logging Numbers

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 329.3  | 550.1  | 653.8  | 1123.1 | 6840.9 | 38237.5 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 668.9  | 805.7  | 1021.6 | 1390.5 | 5099.9 | 22668.9 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1754.6 | 2029.6 | 2456.1 | 2927.5 | 5814.4 | 35212.9 |
| [Quill](https://github.com/odygrd/quill)                                  | 1849.5 | 2088.8 | 2484.8 | 3161.4 | 6044.4 | 92678.4 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2204.3 | 2555.9 | 2890.6 | 3371.9 | 6225.6 | 36747.2 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 2056.2 | 2558.6 | 3906.3 | 4930.6 | 9957.2 | 39808.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3725.6 | 4049.5 | 4528.6 | 5095.5 | 9273.1 | 40635.5 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4079.9 | 4471.6 | 5096.6 | 5652.7 | 11051.0 | 43996.6 |
| [Boost.Log](https://www.boost.org)                                        | 3810.2 | 4057.6 | 5607.7 | 6239.7 | 10433.0 | 41779.2 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 1454.0 | 2364.4 | 3127.7 | 10099.3 | 23764.8 | 64769.2 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 2134.3 | 2961.7 | 3414.7 | 3804.8 | 15388.6 | 59065.6 |
| [Quill](https://github.com/odygrd/quill)                                  | 4256.8 | 4752.1 | 5578.9 | 6763.8 | 47184.6 | 128753.6 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 7725.7 | 8585.7 | 9690.8 | 14738.0 | 34428.4 | 75740.4 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 6773.0 | 9382.1 | 10489.4 | 11218.6 | 21798.6 | 56968.6 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 14129.3 | 22509.4 | 27943.4 | 28945.5 | 38494.7 | 97519.7 |
| [Boost.Log](https://www.boost.org)                                        | 17609.7 | 25814.5 | 30322.9 | 31631.5 | 42599.5 | 105218.6 |
| [spdlog](https://github.com/gabime/spdlog)                                | 23413.7 | 31273.5 | 36977.7 | 38324.8 | 53301.6 | 141607.7 |

### Logging Large Strings

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 293.0  | 370.6  | 553.4  | 1023.8 | 7855.4 | 37214.8 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 481.2  | 644.0  | 874.0  | 1245.1 | 5578.9 | 33495.2 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1714.4 | 2008.5 | 2487.0 | 2935.1 | 5517.6 | 36979.4 |
| [Quill](https://github.com/odygrd/quill)                                  | 1825.6 | 2183.7 | 2678.0 | 3265.5 | 9161.3 | 97900.0 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2167.4 | 2527.7 | 2931.3 | 3406.6 | 6277.7 | 38158.8 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 1746.4 | 1929.3 | 3361.0 | 4264.9 | 10442.8 | 43804.0 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3628.5 | 3947.5 | 4479.2 | 5016.8 | 9508.0 | 41245.9 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4123.3 | 4457.5 | 5020.6 | 5595.7 | 10742.2 | 44278.6 |
| [Boost.Log](https://www.boost.org)                                        | 3709.9 | 4078.8 | 5382.5 | 5906.1 | 8173.3 | 36599.1 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 2101.3 | 2934.6 | 3428.3 | 4041.9 | 15689.7 | 50361.1 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 1485.5 | 2464.2 | 3672.4 | 13620.4 | 27449.7 | 68516.0 |
| [Quill](https://github.com/odygrd/quill)                                  | 4161.3 | 4716.8 | 5664.6 | 7342.2 | 47737.4 | 121297.4 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 5451.4 | 6285.3 | 7628.1 | 16679.8 | 36575.2 | 70852.2 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 6518.0 | 9114.1 | 10288.7 | 10991.8 | 18800.6 | 59794.2 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 14437.5 | 22898.4 | 28419.8 | 29775.0 | 45089.3 | 97704.0 |
| [Boost.Log](https://www.boost.org)                                        | 16206.2 | 24640.5 | 28947.7 | 30581.8 | 45111.5 | 84390.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 21987.4 | 30826.4 | 36823.7 | 38403.5 | 54942.2 | 100610.9 |

### Logging Mixed Arguments

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 450.8  | 673.8  | 892.5  | 4153.1 | 15186.7 | 46163.4 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 733.5  | 868.6  | 1197.9 | 1652.6 | 5912.6 | 37200.8 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1915.2 | 2213.6 | 2697.0 | 3161.9 | 5698.3 | 39488.6 |
| [Quill](https://github.com/odygrd/quill)                                  | 1985.7 | 2350.3 | 2867.3 | 3421.2 | 11356.9 | 95397.7 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2364.9 | 2711.1 | 3241.1 | 3677.9 | 6202.8 | 36547.0 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 2341.1 | 2645.4 | 4238.3 | 7228.8 | 12943.3 | 45877.0 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3776.1 | 4119.5 | 4677.8 | 5273.5 | 17221.8 | 51363.6 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4331.6 | 4683.2 | 5326.6 | 5899.6 | 16440.0 | 52739.6 |
| [Boost.Log](https://www.boost.org)                                        | 4161.3 | 4467.8 | 6017.3 | 7104.0 | 18969.8 | 50687.1 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 3139.1 | 4382.1 | 5129.7 | 7937.9 | 23181.0 | 60303.1 |
| [Quill](https://github.com/odygrd/quill)                                  | 5084.1 | 5792.7 | 7182.1 | 27324.4 | 48305.9 | 131686.9 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 1611.3 | 2648.7 | 8696.3 | 15864.3 | 27012.4 | 66119.6 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 7037.8 | 9768.9 | 11036.8 | 11869.1 | 26606.0 | 60502.7 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 5967.9 | 6948.8 | 12580.4 | 20442.8 | 43338.4 | 79209.9 |
| [Boost.Log](https://www.boost.org)                                        | 17452.4 | 26003.3 | 28986.2 | 30677.3 | 53070.0 | 105707.0 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 15616.4 | 24934.5 | 29746.8 | 31088.0 | 49896.1 | 101378.6 |
| [spdlog](https://github.com/gabime/spdlog)                                | 22886.4 | 31504.1 | 37319.0 | 38961.3 | 59047.6 | 118719.2 |

## Burst of 20 Calls

### Logging Numbers

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 474.4  | 534.5  | 690.3  | 1146.3 | 2956.3 | 4821.3 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 460.6  | 619.5  | 765.0  | 931.1  | 2246.2 | 3083.7 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1690.6 | 1762.2 | 1960.6 | 2475.3 | 3684.7 | 6387.5 |
| [Quill](https://github.com/odygrd/quill)                                  | 1822.5 | 1925.9 | 2219.1 | 2695.0 | 6602.6 | 9605.3 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2032.9 | 2143.6 | 2348.4 | 2783.6 | 4255.4 | 43154.2 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 2196.2 | 2400.1 | 2666.9 | 3122.7 | 4632.7 | 6817.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3710.0 | 3855.8 | 4166.3 | 4703.5 | 6510.8 | 9824.8 |
| [Boost.Log](https://www.boost.org)                                        | 3882.3 | 4042.1 | 4345.2 | 4644.0 | 6195.7 | 13982.9 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4078.2 | 4234.5 | 4549.9 | 4975.0 | 6681.2 | 10202.6 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 3212.3 | 3498.5 | 3879.9 | 4515.5 | 5650.9 | 7145.6 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 2529.7 | 3105.4 | 3930.9 | 4743.0 | 6422.7 | 9793.0 |
| [Quill](https://github.com/odygrd/quill)                                  | 6451.8 | 7191.8 | 8118.5 | 8987.1 | 11896.7 | 16573.0 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 6346.0 | 7715.5 | 8395.6 | 9276.8 | 11082.2 | 15120.6 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 7571.6 | 8921.3 | 10413.7 | 11495.2 | 13470.6 | 16233.1 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 11758.2 | 12732.5 | 13728.3 | 14705.7 | 16745.2 | 26682.7 |
| [spdlog](https://github.com/gabime/spdlog)                                | 17638.8 | 21066.6 | 23322.5 | 24616.9 | 27065.5 | 32169.0 |
| [Boost.Log](https://www.boost.org)                                        | 28985.1 | 30791.2 | 31801.6 | 32649.7 | 34561.6 | 39370.8 |

### Logging Large Strings

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 445.0  | 625.2  | 777.3  | 1069.8 | 2453.2 | 3698.7 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 515.6  | 586.8  | 878.1  | 1349.2 | 2751.9 | 5196.4 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1692.3 | 1783.4 | 1991.2 | 2460.2 | 3878.2 | 6268.9 |
| [Quill](https://github.com/odygrd/quill)                                  | 1879.6 | 2016.7 | 2364.9 | 2972.8 | 6698.3 | 9484.1 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 2042.1 | 2163.7 | 2416.4 | 2829.0 | 4291.9 | 10014.4 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2183.3 | 2282.9 | 2511.7 | 2980.8 | 4516.4 | 7670.8 |
| [Boost.Log](https://www.boost.org)                                        | 3624.3 | 3786.7 | 4112.2 | 4539.6 | 6252.9 | 16665.5 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3621.9 | 3770.0 | 4140.8 | 4713.2 | 6405.7 | 9985.2 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4122.4 | 4339.5 | 4738.2 | 5204.0 | 6706.4 | 9957.3 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 3529.8 | 3821.6 | 4246.8 | 4773.1 | 5931.2 | 7775.1 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 2672.5 | 3401.6 | 4328.5 | 5114.1 | 6915.5 | 10023.8 |
| [Quill](https://github.com/odygrd/quill)                                  | 6499.5 | 7278.9 | 8457.3 | 9434.8 | 12325.8 | 21094.1 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 7580.0 | 8708.7 | 9405.4 | 10245.6 | 12033.9 | 15337.6 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 6737.4 | 8691.0 | 10775.2 | 12151.7 | 14398.4 | 18748.2 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 12793.4 | 13473.0 | 14291.1 | 15051.3 | 17078.0 | 24658.6 |
| [spdlog](https://github.com/gabime/spdlog)                                | 17395.5 | 20887.9 | 23188.2 | 24508.2 | 26962.7 | 33625.8 |
| [Boost.Log](https://www.boost.org)                                        | 19739.4 | 21758.3 | 23739.5 | 24995.0 | 27730.7 | 37183.1 |

### Logging Mixed Arguments

**1 Thread Logging**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 802.3  | 888.6  | 1124.2 | 1739.3 | 2784.0 | 3855.0 |
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 608.7  | 718.6  | 1157.9 | 1553.1 | 2957.2 | 5449.9 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 1807.2 | 1935.6 | 2257.1 | 2814.1 | 4320.6 | 6795.1 |
| [Quill](https://github.com/odygrd/quill)                                  | 2016.9 | 2171.0 | 2693.6 | 3279.1 | 7001.9 | 13560.8 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 2737.4 | 2873.2 | 3105.4 | 3895.1 | 5423.1 | 8195.7 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 2607.4 | 2772.8 | 3202.6 | 3697.8 | 5421.9 | 8875.4 |
| [spdlog](https://github.com/gabime/spdlog)                                | 3813.2 | 3959.4 | 4379.8 | 4795.5 | 6351.5 | 8990.1 |
| [Boost.Log](https://www.boost.org)                                        | 4233.5 | 4495.1 | 4959.2 | 5440.2 | 7250.4 | 19198.3 |
| [lwlog](https://github.com/ChristianPanov/lwlog)                          | 4509.2 | 4677.9 | 5240.9 | 5789.5 | 7456.2 | 10317.9 |

**4 Threads Logging Simultaneously**

| Library                                                                   |  50th  |  75th  |  90th  |  95th  |  99th  | 99.9th |
|---------------------------------------------------------------------------|:------:|:------:|:------:|:------:|:------:|:------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                     | 3633.1 | 4429.4 | 5469.1 | 6241.2 | 7967.7 | 11827.0 |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)          | 4723.3 | 5142.7 | 5839.7 | 6569.4 | 7964.8 | 12568.0 |
| [Quill](https://github.com/odygrd/quill)                                  | 7772.1 | 8720.0 | 9934.1 | 11013.4 | 14183.3 | 32128.8 |
| [BqLog](https://github.com/Tencent/BqLog)                                 | 9373.7 | 10374.4 | 11569.9 | 12631.5 | 14948.0 | 151550.1 |
| [Boost.Log (buffered)](https://www.boost.org)                             | 8421.8 | 10373.1 | 12511.7 | 13724.3 | 15962.8 | 20009.3 |
| [CppLogging](https://github.com/chronoxor/CppLogging)                     | 13912.1 | 14828.8 | 16069.2 | 17111.3 | 19615.1 | 26927.9 |
| [spdlog](https://github.com/gabime/spdlog)                                | 19047.6 | 22355.1 | 24583.7 | 25847.3 | 28488.1 | 34026.8 |
| [Boost.Log](https://www.boost.org)                                        | 29939.7 | 31792.2 | 32839.9 | 33749.5 | 36355.5 | 158188.4 |

## Throughput

**Text log, 1 producer thread**

| Library                                                                    | million msg/second | elapsed time | producers done | file size  |
|----------------------------------------------------------------------------|:------------------:|:------------:|:--------------:|:----------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                      |        2.02        |   1981 ms    |    1981 ms     |  459.7 MB  |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)           |        1.34        |   2995 ms    |    2995 ms     |  436.2 MB  |
| [BqLog](https://github.com/Tencent/BqLog)                                  |        0.55        |   7324 ms    |    7324 ms     |  461.5 MB  |
| [Quill](https://github.com/odygrd/quill)                                   |        0.50        |   7985 ms    |    7985 ms     |  455.7 MB  |
| [CppLogging](https://github.com/chronoxor/CppLogging)                      |        0.44        |   9125 ms    |    9125 ms     |  436.2 MB  |
| [Boost.Log (buffered)](https://www.boost.org)                              |        0.43        |   9380 ms    |    9380 ms     |  440.6 MB  |
| [spdlog](https://github.com/gabime/spdlog)                                 |        0.26        |   15178 ms   |    15178 ms    |  459.7 MB  |
| [Boost.Log](https://www.boost.org)                                         |        0.25        |   16204 ms   |    16204 ms    |  440.6 MB  |
| [lwlog](https://github.com/ChristianPanov/lwlog)                           |        0.23        |   17640 ms   |    17640 ms    |  462.0 MB  |

**Text log, 4 producer threads**

| Library                                                                    | million msg/second | elapsed time | producers done | file size  |
|----------------------------------------------------------------------------|:------------------:|:------------:|:--------------:|:----------:|
| [spdlog (buffered)](https://github.com/gabime/spdlog)                      |        1.29        |   3089 ms    |    3089 ms     |  458.7 MB  |
| [CppLogging (buffered)](https://github.com/chronoxor/CppLogging)           |        0.96        |   4164 ms    |    4164 ms     |  436.2 MB  |
| [Quill](https://github.com/odygrd/quill)                                   |        0.51        |   7837 ms    |    7837 ms     |  453.7 MB  |
| [Boost.Log (buffered)](https://www.boost.org)                              |        0.50        |   7961 ms    |    7961 ms     |  440.6 MB  |
| [BqLog](https://github.com/Tencent/BqLog)                                  |        0.37        |   10811 ms   |    10811 ms    |  460.5 MB  |
| [CppLogging](https://github.com/chronoxor/CppLogging)                      |        0.28        |   14166 ms   |    14166 ms    |  436.2 MB  |
| [spdlog](https://github.com/gabime/spdlog)                                 |        0.21        |   19416 ms   |    19416 ms    |  458.7 MB  |
| [Boost.Log](https://www.boost.org)                                         |        0.14        |   28592 ms   |    28592 ms    |  440.6 MB  |

