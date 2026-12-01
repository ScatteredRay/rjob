cmake_minimum_required(VERSION 3.15)

project(rjob)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/external/relacy)

add_executable(rjob_test rjob/rjob.cpp rjob/rjob_test.cpp rjob/rjob_platform_null.cpp rjob/test_main.cpp rjob/rjob_relacy_test.cpp)

target_include_directories(rjob_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/external/doctest/doctest)
target_link_libraries(rjob_test PRIVATE relacy::relacy)