cmake_minimum_required(VERSION 3.18)

include(FetchContent)

set(HTTPLIB_COMPILE_OPENSSL_SUPPORT OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.16.3
)
FetchContent_MakeAvailable(httplib)

FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

set(METRICSD_SOURCES
  src/main.cpp
  src/bootstrap/static_root.cpp
  src/application/cpu_usage.cpp
  src/application/process_ranker.cpp
  src/application/metrics_collector.cpp
  src/adapters/proc/process_stat_parser.cpp
  src/adapters/proc/proc_metrics_source.cpp
  src/adapters/http/metrics_json.cpp
  src/adapters/http/http_server.cpp
)

add_executable(metricsd ${METRICSD_SOURCES})

target_include_directories(metricsd PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(metricsd PRIVATE httplib::httplib nlohmann_json::nlohmann_json)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(metricsd PRIVATE -Wall -Wextra -Wpedantic)
endif()
