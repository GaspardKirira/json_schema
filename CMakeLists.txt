cmake_minimum_required(VERSION 3.20)
project(json_schema LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------------
# nlohmann_json dependency
# ------------------------------------------------------------------

include(FetchContent)

find_package(nlohmann_json QUIET)

if(NOT nlohmann_json_FOUND)
  message(STATUS "nlohmann_json not found. Fetching...")

  FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
  )

  FetchContent_MakeAvailable(nlohmann_json)
endif()

# ------------------------------------------------------------------
# Library
# ------------------------------------------------------------------

add_library(json_schema INTERFACE)
add_library(json_schema::json_schema ALIAS json_schema)

target_include_directories(json_schema INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(json_schema INTERFACE
  nlohmann_json::nlohmann_json
)

if (MSVC)
  target_compile_options(json_schema INTERFACE /W4 /permissive-)
else()
  target_compile_options(json_schema INTERFACE -Wall -Wextra -Wpedantic)
endif()

# ------------------------------------------------------------------
# Tests
# ------------------------------------------------------------------

include(CTest)
enable_testing()

add_executable(json_schema_basic_test tests/test_basic.cpp)

target_link_libraries(json_schema_basic_test PRIVATE
  json_schema::json_schema
)

add_test(NAME json_schema.basic COMMAND json_schema_basic_test)
