# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-src"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-build"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/tmp"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/src/googletest-stamp"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/src"
  "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/src/googletest-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/src/googletest-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/path/to/CLionProjects/g3log/cmake-build-debug/googletest-download/googletest-prefix/src/googletest-stamp${cfgdir}") # cfgdir has leading slash
endif()
