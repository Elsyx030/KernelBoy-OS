cmake_minimum_required(VERSION 3.16)

project(KernelBoy VERSION 0.0.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

add_library(kernelboy_graphics src/graphics.cpp)
target_include_directories(kernelboy_graphics PUBLIC include)

target_link_libraries(kernelboy_graphics PUBLIC
    PkgConfig::SDL2
    PkgConfig::SDL2_TTF
)

add_library(kernelboy_input src/input.cpp)
target_include_directories(kernelboy_input PUBLIC include)

add_executable(kernelboy src/app.cpp)

target_link_libraries(kernelboy PRIVATE
    kernelboy_graphics
    kernelboy_input
)

add_executable(kernelboy_cli src/main.cpp src/system.cpp)
target_include_directories(kernelboy_cli PRIVATE include)

enable_testing()

add_executable(input_test tests/input_test.cpp)
target_link_libraries(input_test PRIVATE kernelboy_input)

add_test(NAME InputTest COMMAND input_test)

add_executable(graphics_test tests/graphics_test.cpp)
target_link_libraries(graphics_test PRIVATE kernelboy_graphics)

add_test(NAME GraphicsTest COMMAND graphics_test)

set_tests_properties(GraphicsTest PROPERTIES
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

add_executable(video_test tests/video_test.cpp)
target_link_libraries(video_test PRIVATE PkgConfig::SDL2)

add_library(kernelboy_screen src/screen.cpp)
target_include_directories(kernelboy_screen PUBLIC include)

target_link_libraries(kernelboy PRIVATE kernelboy_screen)

add_executable(screen_test tests/screen_test.cpp)
target_link_libraries(screen_test PRIVATE kernelboy_screen)

add_test(NAME ScreenTest COMMAND screen_test)

add_library(kernelboy_telemetry src/telemetry.cpp)
target_include_directories(kernelboy_telemetry PUBLIC include)

target_link_libraries(kernelboy PRIVATE kernelboy_telemetry)

add_executable(telemetry_test tests/telemetry_test.cpp)
target_link_libraries(telemetry_test PRIVATE kernelboy_telemetry)

add_test(NAME TelemetryTest COMMAND telemetry_test)

add_library(kernelboy_dashboard src/dashboard.cpp)
target_include_directories(kernelboy_dashboard PUBLIC include)

target_link_libraries(kernelboy_dashboard PUBLIC
    PkgConfig::SDL2
    PkgConfig::SDL2_TTF
    kernelboy_telemetry
)

target_link_libraries(kernelboy PRIVATE kernelboy_dashboard)

find_package(Threads REQUIRED)

add_library(kernelboy_cpu src/cpu.cpp)
target_include_directories(kernelboy_cpu PUBLIC include)

target_link_libraries(kernelboy PRIVATE kernelboy_cpu)

add_executable(cpu_test tests/cpu_test.cpp)
target_link_libraries(cpu_test PRIVATE
    kernelboy_cpu
    Threads::Threads
)

add_test(NAME CpuTest COMMAND cpu_test)

add_library(kernelboy_controller src/controller.cpp)

target_include_directories(kernelboy_controller PUBLIC include)

target_link_libraries(kernelboy_controller PUBLIC
    PkgConfig::SDL2
)

target_link_libraries(kernelboy PRIVATE
    kernelboy_controller
)

add_executable(controller_test tests/controller_test.cpp)

target_link_libraries(controller_test PRIVATE
    kernelboy_controller
)

add_test(NAME ControllerTest COMMAND controller_test)

find_package(SQLite3 REQUIRED)

add_library(kernelboy_scanner src/scanner.cpp)

target_include_directories(kernelboy_scanner PUBLIC include)

target_link_libraries(kernelboy_scanner PUBLIC SQLite::SQLite3)

add_executable(scanner src/scanner_main.cpp)

target_link_libraries(scanner PRIVATE kernelboy_scanner)

add_library(kernelboy_library src/library.cpp)

target_include_directories(kernelboy_library PUBLIC include)

target_link_libraries(kernelboy_library PUBLIC SQLite::SQLite3)

target_link_libraries(kernelboy PRIVATE kernelboy_library)

add_executable(library_test tests/library_test.cpp)

target_link_libraries(library_test PRIVATE kernelboy_library)

add_test(NAME LibraryTest COMMAND library_test)
target_link_libraries(kernelboy_graphics PUBLIC kernelboy_library)
