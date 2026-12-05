function(add_executables_for_several_dirs DIR_NAMES EXECUTABLE_NAMES)
  foreach(exec_name dir_name IN ZIP_LISTS ${EXECUTABLE_NAMES} ${DIR_NAMES})
    add_executable(${exec_name} ${dir_name}/${exec_name}.cpp)
  endforeach()

  add_target_compile_options_and_link_gtest_library(${EXECUTABLE_NAMES})
endfunction()

function(add_executables_for_single_dir DIR_NAME EXECUTABLE_NAMES)
  foreach(exec_name IN LISTS ${EXECUTABLE_NAMES})
    add_executable(${exec_name} ${DIR_NAME}/${exec_name}.cpp)
  endforeach()

  add_target_compile_options_and_link_gtest_library(${EXECUTABLE_NAMES})
endfunction()

create_executable_names_from_dirs(DS_DIR_NAMES DS_EXECUTABLE_NAMES)
add_executables_for_several_dirs(DS_DIR_NAMES DS_EXECUTABLE_NAMES)

set(QUEUE_DIR_NAME queue)
set(QUEUE_EXECUTABLE_NAMES test_dynamic_queue test_ring_buffer_queue test_stack_queue)

add_executables_for_single_dir(${QUEUE_DIR_NAME} QUEUE_EXECUTABLE_NAMES)
