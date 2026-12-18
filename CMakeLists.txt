cmake_minimum_required(VERSION 3.16)
project(WristNavNavigation VERSION 0.0.3 LANGUAGES CXX)

add_library(wristnav_navigation STATIC navigation/navigation_core.cpp)
target_include_directories(wristnav_navigation PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/navigation")
target_compile_features(wristnav_navigation PUBLIC cxx_std_17)
set_target_properties(wristnav_navigation PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)

include(CTest)
if(BUILD_TESTING)
    add_executable(navigation_tests tests/navigation/navigation_tests.cpp)
    target_link_libraries(navigation_tests PRIVATE wristnav_navigation)
    set_target_properties(navigation_tests PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS OFF)
    add_test(NAME navigation_cpp
             COMMAND navigation_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/navigation/cases.tsv")

    find_program(NODE_EXECUTABLE NAMES node)
    if(NODE_EXECUTABLE)
        add_test(NAME navigation_js_reference
                 COMMAND "${NODE_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/navigation/compare-simulator.cjs")
    endif()
endif()

foreach(target wristnav_navigation navigation_tests)
    if(TARGET "${target}")
        if(MSVC)
            target_compile_options("${target}" PRIVATE /W4 /utf-8)
        elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options("${target}" PRIVATE -Wall -Wextra -Wpedantic)
        endif()
    endif()
endforeach()

option(WRISTNAV_BUILD_NATIVE_SIM "Build the LVGL desktop simulator" OFF)
if(WRISTNAV_BUILD_NATIVE_SIM)
    enable_language(C)
    add_subdirectory(native)
endif()
