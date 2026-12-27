cmake_minimum_required(VERSION 3.28)

project(jlink)

set(JLINK_USE_FAKE_DLL
    OFF
    CACHE BOOL "Use an in-process fake of the jlink DLL for testing without hardware")

add_library(jlink INTERFACE)
target_include_directories(jlink INTERFACE src)

if(JLINK_USE_FAKE_DLL)
    add_library(jlink_fake_dll STATIC src/jlink/JLinkFakeDLL.cpp)
    target_compile_features(jlink_fake_dll PUBLIC cxx_std_26)
    target_link_libraries(jlink INTERFACE jlink_fake_dll)
else()
    find_library(libjlinkarm jlinkarm HINTS /opt/SEGGER/JLink)

    if(libjlinkarm)
        target_link_libraries(jlink INTERFACE ${libjlinkarm})
    else()
        # A machine without SEGGER's software: a stand-in, so that a program with a second way to its target links and
        # runs. JLINK_LIBRARY_ABSENT is JLink::builtIn's (JLink.hpp).
        message(STATUS "jlink: SEGGER's library (libjlinkarm) not found - built without it, no J-Link can be used")
        add_library(jlink_absent STATIC src/jlink/JLinkAbsent.cpp)
        target_compile_features(jlink_absent PUBLIC cxx_std_26)
        target_link_libraries(jlink INTERFACE jlink_absent)
        target_compile_definitions(jlink INTERFACE JLINK_LIBRARY_ABSENT)
        # looked for again at every build where SEGGER's installer puts it: the next build after it takes the library
        file(GLOB jlinkarm_installed CONFIGURE_DEPENDS /opt/SEGGER/JLink/libjlinkarm.so*)
    endif()
endif()

add_library(jlink::jlink ALIAS jlink)
