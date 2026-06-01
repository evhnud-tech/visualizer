cmake_minimum_required(VERSION 3.10)

project(SortVisualizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(BUILD_GUI "Build GUI with SDL2" OFF)
option(BUILD_TESTS "Build unit tests" OFF)

add_library(sortvis_core STATIC)

target_sources(sortvis_core PRIVATE
    src/core/ArrayFileReader.cpp
    src/core/Renderer.cpp
    src/core/SortRegistry.cpp
    src/core/SortVisualizer.cpp
    src/core/StatsExporter.cpp
    src/sorts/BubbleSort.cpp
    src/sorts/HeapSort.cpp
    src/sorts/InsertionSort.cpp
    src/sorts/MergeSort.cpp
    src/sorts/QuickSort.cpp
    src/sorts/SelectionSort.cpp
    src/gui/ExecutionController.cpp
)

add_executable(target_exec)

target_link_libraries(target_exec PRIVATE sortvis_core)

if(BUILD_GUI)
    find_package(SDL2 REQUIRED)
    find_package(SDL2_ttf REQUIRED)
    target_sources(target_exec PRIVATE src/gui_main.cpp src/gui/GuiApp.cpp src/gui/GuiRenderer.cpp src/gui/ExecutionController.cpp)
    target_compile_definitions(target_exec PRIVATE SDL_MAIN_HANDLED)
else()
    target_sources(target_exec PRIVATE src/main.cpp)
endif()

target_include_directories(target_exec PRIVATE include)
target_include_directories(sortvis_core PUBLIC include)

target_compile_options(target_exec PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

if(BUILD_GUI)
    target_include_directories(target_exec PRIVATE include/gui)
    target_link_libraries(target_exec PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf)
endif()

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.4.0
    )
    FetchContent_MakeAvailable(catch2)

    add_subdirectory(tests)
endif()
