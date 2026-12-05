cmake_minimum_required(VERSION 3.20)
project(custom_ads LANGUAGES CXX)

set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_CLANG_TIDY "clang-tidy;--warnings-as-errors=*")

if(EXISTS "${CMAKE_SOURCE_DIR}/.git")
  file(COPY "${CMAKE_SOURCE_DIR}/hooks/pre-commit"
       DESTINATION "${CMAKE_SOURCE_DIR}/.git/hooks"
       FILE_PERMISSIONS
         OWNER_READ OWNER_WRITE OWNER_EXECUTE
         GROUP_READ GROUP_EXECUTE
         WORLD_READ WORLD_EXECUTE)
endif()

set(SOURCE_DIR ads)
set(UNITTESTS_DIR tests)

set(CMAKE_CXX_FLAGS_RELEASE "")
set(CMAKE_CXX_FLAGS_DEBUG "")

list(APPEND GCC_RELEASE_BUILD_TYPE_COMPILE_FLAGS -DNDEBUG -O2)

list(
  APPEND
  GCC_DEBUG_BUILD_TYPE_COMPILE_FLAGS
  -g
  -Werror
  -Wall
  -Wextra
  -Wpedantic
  -Wcast-align
  -Wcast-qual
  -Wconversion
  -Wctor-dtor-privacy
  -Wenum-compare
  -Wfloat-equal
  -Wnon-virtual-dtor
  -Wold-style-cast
  -Woverloaded-virtual
  -Wredundant-decls
  -Wsign-conversion
  -Wsign-promo)

# Executable names for tests
list(APPEND ALGO_DIR_NAMES aho_corasick euclidean kmp sieve)
list(APPEND DS_DIR_NAMES heap map segment_tree stack)

# Algorithms that does not contain cpp files
list(APPEND ALGO_HEADER_FILES_ONLY aho_corasick)

include_directories(${SOURCE_DIR})
include_directories(${UNITTESTS_DIR})
add_subdirectory(${SOURCE_DIR})

# tests
enable_testing()
find_package(GTest REQUIRED)
add_subdirectory(${UNITTESTS_DIR})
