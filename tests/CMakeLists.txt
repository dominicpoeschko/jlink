cmake_minimum_required(VERSION 3.28)
project(jlink_tests CXX)

# jlink's host tests, against the in-process fake DLL and without any library: `cmake -S tests -B build -G Ninja &&
# cmake --build build && ctest --test-dir build`. cmake_helpers comes by FetchContent
# (FETCHCONTENT_SOURCE_DIR_CMAKE_HELPERS points it at a local checkout).
include(FetchContent)

FetchContent_Declare(
    cmake_helpers
    GIT_REPOSITORY https://github.com/dominicpoeschko/cmake_helpers.git
    GIT_TAG master)

FetchContent_MakeAvailable(cmake_helpers)

include(${cmake_helpers_SOURCE_DIR}/BuildOptions.cmake)

set(JLINK_USE_FAKE_DLL
    ON
    CACHE BOOL "" FORCE)
add_subdirectory(../ ${CMAKE_CURRENT_BINARY_DIR}/jlink)
# the fake returns std::vector to the test: with USE_STDLIB_DEBUG both sides must agree on its layout
target_add_stdlib_debug_flags(jlink_fake_dll PRIVATE)
target_add_sanitizer_flags(jlink_fake_dll PRIVATE)

enable_testing()

add_executable(jlink_tests jlink_tests.cpp)
target_link_libraries(jlink_tests PRIVATE jlink::jlink)
target_compile_features(jlink_tests PRIVATE cxx_std_26)
target_add_default_build_options(jlink_tests PRIVATE)
# the test writes its RAM image's hex file into the working directory
add_test(
    NAME jlink_tests
    COMMAND jlink_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
set_tests_properties(jlink_tests PROPERTIES TIMEOUT 60)

# a machine without SEGGER's library: the stand-in ../CMakeLists.txt takes then, with this tree's warnings and
# sanitizers
add_executable(jlink_absent_tests jlink_absent_tests.cpp ../src/jlink/JLinkAbsent.cpp)
target_include_directories(jlink_absent_tests PRIVATE ../src)
target_compile_definitions(jlink_absent_tests PRIVATE JLINK_LIBRARY_ABSENT)
target_compile_features(jlink_absent_tests PRIVATE cxx_std_26)
target_add_default_build_options(jlink_absent_tests PRIVATE)
add_test(NAME jlink_absent_tests COMMAND jlink_absent_tests)
set_tests_properties(jlink_absent_tests PROPERTIES TIMEOUT 60)

# and that ../CMakeLists.txt takes it: configured where find_library() sees an empty folder for a root, whatever this
# machine has
set(empty_root ${CMAKE_CURRENT_BINARY_DIR}/empty_root)
file(MAKE_DIRECTORY ${empty_root})
add_test(
    NAME jlink_library_not_found
    COMMAND
        ${CMAKE_CTEST_COMMAND} --build-and-test ${CMAKE_CURRENT_SOURCE_DIR}/library_absent
        ${CMAKE_CURRENT_BINARY_DIR}/library_absent --build-generator ${CMAKE_GENERATOR} --build-makeprogram
        ${CMAKE_MAKE_PROGRAM} --build-options -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
        -DCMAKE_FIND_ROOT_PATH=${empty_root} -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY --test-command jlink_absent_tests)
set_tests_properties(jlink_library_not_found PROPERTIES TIMEOUT 300)
