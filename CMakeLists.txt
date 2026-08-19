cmake_minimum_required(VERSION 3.16)

project(
    MediLogEngine
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static -static-libgcc -static-libstdc++")
endif()

add_library(
    MediLogCore
    src/MediLogEngine.cpp
    src/JsonReporter.cpp
    src/TextReporter.cpp
)

target_include_directories(
    MediLogCore
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(
    MediLogEngine
    src/main.cpp
)

target_link_libraries(
    MediLogEngine
    PRIVATE
    MediLogCore
)

if(MSVC)
    target_compile_options(
        MediLogCore
        PRIVATE
        /W4
    )

    target_compile_options(
        MediLogEngine
        PRIVATE
        /W4
    )
endif()

enable_testing()

find_package(GTest QUIET)

if(GTest_FOUND)
    add_executable(
        MediLogTests
        tests/test_log_parser.cpp
    )

    target_link_libraries(
        MediLogTests
        PRIVATE
        MediLogCore
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(MediLogTests)
endif()

add_executable(
    LogGenerator
    tools/generate_logs.cpp
)