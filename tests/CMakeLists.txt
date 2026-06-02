cmake_minimum_required(VERSION 3.10)

# Сборка тестов (Catch2) — цель `tests_runner` собирает все тестовые файлы
# и запускается как один исполняемый тест.
# tests/CMakeLists.txt

add_executable(tests_runner
    test_bubblesort.cpp
    test_sortregistry.cpp
    test_arrayfilereader.cpp
    test_statsexporter.cpp
    test_executioncontroller.cpp
    scenario_mini.cpp
)

add_executable(scenario_runner
    scenario_runner.cpp
)

target_include_directories(tests_runner PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(scenario_runner PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(tests_runner PRIVATE sortvis_core Catch2::Catch2WithMain)
target_link_libraries(scenario_runner PRIVATE sortvis_core)

add_test(NAME unit_tests COMMAND tests_runner)
