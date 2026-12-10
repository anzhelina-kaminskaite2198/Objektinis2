cmake_minimum_required(VERSION 3.14)
project(Objektinis LANGUAGES CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
 
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
 
add_library(studentas_lib Studentas.cpp)
target_include_directories(studentas_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(studentai main.cpp TestiniaiFailai.cpp)
target_link_libraries(studentai PRIVATE studentas_lib)
 
if(MSVC)
    target_compile_options(studentai PRIVATE /W4)
else()
    target_compile_options(studentai PRIVATE -Wall -Wextra)
endif()


option(BUILD_TESTS "Kompiliuoti unit testus" ON)
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    # Windows: naudoti tą pačią CRT kaip ir projektas
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(unit_tests tests/unit_tests.cpp)
    target_link_libraries(unit_tests PRIVATE studentas_lib GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(unit_tests)
endif()