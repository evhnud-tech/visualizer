cmake_minimum_required(VERSION 3.10)

# tests/CMakeLists.txt

add_executable(tests_runner
    test_bubblesort.cpp
    test_sortregistry.cpp
    test_arrayfilereader.cpp
    test_statsexporter.cpp
    test_executioncontroller.cpp
    scenario_mini.cpp
)

target_include_directories(tests_runner PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(tests_runner PRIVATE sortvis_core Catch2::Catch2WithMain)

add_test(NAME unit_tests COMMAND tests_runner)
