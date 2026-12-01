cmake_minimum_required(VERSION 3.15)

project(rjob)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/external/relacy)

add_executable(rjob_test rjob/rjob.cpp rjob/test.cpp rjob/platform_null.cpp rjob/test_main.cpp rjob/relacy_test.cpp)

target_include_directories(rjob_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/external/doctest/doctest)
target_include_directories(rjob_test PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(rjob_test PRIVATE relacy::relacy)

# Relacy defines an inline new/delete, not our code, so suppress.
target_compile_options(rjob_test PRIVATE "-Wno-inline-new-delete")
