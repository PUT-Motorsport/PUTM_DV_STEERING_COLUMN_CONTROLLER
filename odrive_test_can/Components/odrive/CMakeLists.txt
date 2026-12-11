cmake_minimum_required(VERSION 3.10.0)

add_library(odrive)

target_sources(odrive
    PRIVATE
        src/odrive.cpp
)

target_include_directories(odrive
    PUBLIC
        include/
        ../PUTM_VP_CAN_LIBRARY_RAII/include/
        ../PUTM_VP_CAN_LIBRARY_RAII/include/can_headers/
)



