function(create_executable_names_from_dirs DIR_NAMES EXECUTABLE_NAMES)
  set(result "")
  foreach(dir IN LISTS ${DIR_NAMES})
    string(PREPEND dir "test_")
    list(APPEND result "${dir}")
  endforeach()

  # Make variable visible to all subdirectories
  set(${EXECUTABLE_NAMES}
      "${result}"
      CACHE INTERNAL "Executable names list")
endfunction()

function(add_target_compile_options EXECUTABLE_NAMES)
  if(CMAKE_BUILD_TYPE STREQUAL Release)
    message(STATUS "RELEASE BUILD TYPE")
    foreach(exec_name IN LISTS ${EXECUTABLE_NAMES})
      target_compile_options(${exec_name}
                             PUBLIC ${GCC_RELEASE_BUILD_TYPE_COMPILE_FLAGS})
    endforeach()
  endif()

  if(CMAKE_BUILD_TYPE STREQUAL Debug)
    message(STATUS "DEBUG BUILD TYPE")
    foreach(exec_name IN LISTS ${EXECUTABLE_NAMES})
      target_compile_options(${exec_name}
                             PUBLIC ${GCC_DEBUG_BUILD_TYPE_COMPILE_FLAGS})
    endforeach()
  endif()
endfunction()

function(link_gtest_library EXECUTABLE_NAMES)
  foreach(exec_name IN LISTS ${EXECUTABLE_NAMES})
    target_link_libraries(${exec_name} PRIVATE GTest::GTest)
    add_test(g${exec_name} ${exec_name})
  endforeach()
endfunction()

function(add_target_compile_options_and_link_gtest_library EXECUTABLE_NAMES)
  add_target_compile_options(${EXECUTABLE_NAMES})
  link_gtest_library(${EXECUTABLE_NAMES})
endfunction()

set(ALGO_DIR algo)
set(DS_DIR ds)

add_subdirectory(${ALGO_DIR})
add_subdirectory(${DS_DIR})
