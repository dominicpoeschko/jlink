# ../../CMakeLists.txt as a machine without SEGGER's library configures it, and a program that links what it gives. Its
# own project: the test tree above has the fake DLL in the same target. Configured, built and run by the test
# jlink_library_not_found (../CMakeLists.txt), which hides a library this machine may have.
cmake_minimum_required(VERSION 3.28)
project(jlink_library_absent CXX)

add_subdirectory(../.. ${CMAKE_CURRENT_BINARY_DIR}/jlink)

add_executable(jlink_absent_tests ../jlink_absent_tests.cpp)
target_link_libraries(jlink_absent_tests PRIVATE jlink::jlink)
target_compile_features(jlink_absent_tests PRIVATE cxx_std_26)
