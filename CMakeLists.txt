#
# Author: Claude (Anthropic)
#
# SPDX-License-Identifier: Unlicense
#
# CMake build for libaskhttp, its tests and the examples.
#   cmake --preset debug && cmake --build --preset debug && ctest --preset debug
#
cmake_minimum_required(VERSION 3.21)
project(libaskhttp LANGUAGES CXX)

get_property(_askhttp_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT _askhttp_multi_config AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(ASKHTTP_BUILD_TESTS "Build the Boost.Test runner" ${PROJECT_IS_TOP_LEVEL})
option(ASKHTTP_BUILD_EXAMPLES "Build the examples (examples/)" ${PROJECT_IS_TOP_LEVEL})
option(ASKHTTP_COMPILE_BOOST_JSON "Compile Boost.JSON into the library (src/json_impl.cpp)" ON)

find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Boost 1.81 CONFIG QUIET)
if(NOT TARGET Boost::headers)
  find_path(ASKHTTP_BOOST_INCLUDE_DIR boost/version.hpp)
  if(NOT ASKHTTP_BOOST_INCLUDE_DIR)
    message(FATAL_ERROR
      "Boost >= 1.81 not found: set CMAKE_PREFIX_PATH or ASKHTTP_BOOST_INCLUDE_DIR")
      endif()
      file(STRINGS "${ASKHTTP_BOOST_INCLUDE_DIR}/boost/version.hpp" _askhttp_boost_ver
       REGEX "^#define BOOST_VERSION [0-9]+")
      string(REGEX REPLACE ".* ([0-9]+)$" "\\1" _askhttp_boost_ver "${_askhttp_boost_ver}")
      if(_askhttp_boost_ver LESS 108100)
      message(FATAL_ERROR "Boost >= 1.81 required, found BOOST_VERSION ${_askhttp_boost_ver} in ${ASKHTTP_BOOST_INCLUDE_DIR}")
      endif()
  add_library(Boost::headers INTERFACE IMPORTED)
  target_include_directories(Boost::headers INTERFACE "${ASKHTTP_BOOST_INCLUDE_DIR}")
endif()

set(CMAKE_CXX_EXTENSIONS OFF)

# -Wall on every target, DEBUG in debug builds.
function(askhttp_common_options tgt)
  target_compile_options(${tgt} PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall>)
  target_compile_definitions(${tgt} PRIVATE $<$<CONFIG:Debug>:DEBUG>)
endfunction()

add_library(askhttp STATIC
  src/file_format.cpp
  src/json_escape.cpp
  src/json_fields.cpp
  src/json_rpc.cpp
  src/json_writer.cpp
  src/log.cpp
  src/mcp.cpp
  src/mime_type.cpp
  src/parse_uri.cpp
  src/provider.cpp
  src/query.cpp
  src/server.cpp
  src/string_view.cpp
  include/askhttp/file_format.hpp
  include/askhttp/json_escape.hpp
  include/askhttp/json_fields.hpp
  include/askhttp/json_rpc.hpp
  include/askhttp/json_writer.hpp
  include/askhttp/log.hpp
  include/askhttp/mcp.hpp
  include/askhttp/provider.hpp
  include/askhttp/query.hpp
  include/askhttp/server.hpp
  include/askhttp/string_view.hpp
  src/mime_type.hpp
  src/parse_uri.hpp
  src/read_stream.hpp
  src/server_session.hpp
)
if(ASKHTTP_COMPILE_BOOST_JSON)
  target_sources(askhttp PRIVATE src/json_impl.cpp)
endif()
add_library(askhttp::askhttp ALIAS askhttp)
target_compile_features(askhttp PUBLIC cxx_std_20)
target_include_directories(askhttp
  PUBLIC  "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(askhttp PUBLIC
  Boost::headers
  OpenSSL::SSL
  OpenSSL::Crypto
  Threads::Threads
)
askhttp_common_options(askhttp)

if(ASKHTTP_BUILD_TESTS)
  enable_testing()
  add_executable(askhttp_tests
    tests/main.cpp
    tests/test_file_upload.cpp
    tests/test_include_order.cpp
    tests/test_json.cpp
    tests/test_logging.cpp
    tests/test_mcp_endpoint.cpp
    tests/test_request_handling.cpp
    tests/test_server.cpp
    tests/test_uri.cpp
  )
  target_link_libraries(askhttp_tests PRIVATE askhttp::askhttp)
  # Tests also cover internal headers (server_session.hpp, parse_uri.hpp, ...).
  target_include_directories(askhttp_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
  askhttp_common_options(askhttp_tests)
  # One CTest entry: the end-to-end suites share ASKHTTP_TEST_PORT, so they
  # must not run in parallel under "ctest -j".
  add_test(NAME askhttp_tests COMMAND askhttp_tests)
endif()

if(ASKHTTP_BUILD_EXAMPLES)
  add_executable(mcp_example examples/mcp_server/main.cpp)
  target_link_libraries(mcp_example PRIVATE askhttp::askhttp)
  askhttp_common_options(mcp_example)

  add_executable(static_example examples/static_site/main.cpp)
  target_link_libraries(static_example PRIVATE askhttp::askhttp)
  target_compile_definitions(static_example PRIVATE
    STATIC_EXAMPLE_WWW_DIR="${CMAKE_CURRENT_SOURCE_DIR}/examples/static_site/www")
  askhttp_common_options(static_example)
endif()
