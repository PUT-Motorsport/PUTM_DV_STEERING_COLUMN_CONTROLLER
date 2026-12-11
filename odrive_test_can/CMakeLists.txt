cmake_minimum_required(VERSION 3.10.0)
project(odrive_test_can VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(Components/odrive)

add_executable(odrive_test_can)

target_sources(odrive_test_can
    PRIVATE
        src/main.cpp
        src/steering_column_controller.cpp
)

target_include_directories(odrive_test_can
    PUBLIC
        include/
        ../Components/PUTM_VP_CAN_LIBRARY_RAII/include/
        ../Components/PUTM_VP_CAN_LIBRARY_RAII/include/can_headers/
)

target_link_libraries(odrive_test_can
    odrive
)

include(CTest)
enable_testing()

