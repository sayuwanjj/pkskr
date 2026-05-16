cmake_minimum_required(VERSION 3.10)
project(SortingVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PKS_BUILD_TESTS "Build unit tests" ON)
option(PKS_BUILD_SCENARIOS "Build test scenario mini-programs" ON)
option(PKS_USE_SYSTEM_GTEST "Use installed GoogleTest instead of the bundled lightweight GoogleTest-compatible runner" OFF)
option(PKS_FETCH_GTEST "Download GoogleTest with FetchContent during CMake configure" OFF)

add_library(pks_core
    src/AlgorithmRegistry.cpp
    src/ArrayInput.cpp
    src/Application.cpp
    src/ConsoleVisualizer.cpp
    src/Menu.cpp
    src/RandomArrayGenerator.cpp
    src/SortAlgorithms.cpp
)

target_include_directories(pks_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(sorting_visualizer src/main.cpp)
target_link_libraries(sorting_visualizer PRIVATE pks_core)

if(PKS_BUILD_TESTS)
    enable_testing()

    if(PKS_USE_SYSTEM_GTEST)
        find_package(GTest REQUIRED)
        set(PKS_TEST_LIBS pks_core GTest::gtest_main)
    elseif(PKS_FETCH_GTEST)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
        set(PKS_TEST_LIBS pks_core GTest::gtest_main)
    else()
        add_library(pks_mini_gtest INTERFACE)
        target_include_directories(pks_mini_gtest INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
        set(PKS_TEST_LIBS pks_core pks_mini_gtest)
    endif()

    add_executable(unit_tests
        tests/test_main.cpp
        tests/test_algorithm_registry.cpp
        tests/test_array_input.cpp
        tests/test_console_visualizer.cpp
        tests/test_menu.cpp
        tests/test_random_array_generator.cpp
        tests/test_sort_algorithms.cpp
    )
    target_link_libraries(unit_tests PRIVATE ${PKS_TEST_LIBS})
    add_test(NAME unit_tests COMMAND unit_tests)
endif()

if(PKS_BUILD_SCENARIOS)
    add_executable(scenario_auto_bubble tests/scenarios/scenario_auto_bubble.cpp)
    target_link_libraries(scenario_auto_bubble PRIVATE pks_core)

    add_executable(scenario_custom_array_insertion tests/scenarios/scenario_custom_array_insertion.cpp)
    target_link_libraries(scenario_custom_array_insertion PRIVATE pks_core)

    add_executable(scenario_registry_custom_algorithm tests/scenarios/scenario_registry_custom_algorithm.cpp)
    target_link_libraries(scenario_registry_custom_algorithm PRIVATE pks_core)
endif()
