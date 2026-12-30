cmake_minimum_required(VERSION 3.20)

project(logger
    VERSION 1.0.0
    DESCRIPTION "Header-only Logger library"
    LANGUAGES CXX
)

option(LOGGER_DEBUGCONFIG "Enable logger debug configuration" OFF)

add_library(logger INTERFACE)
add_library(logger::logger ALIAS logger)

target_compile_features(logger
    INTERFACE
        cxx_std_23
)

target_include_directories(logger
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(LOGGER_DEBUGCONFIG)
    target_compile_definitions(logger
        INTERFACE
            CONFIG_DEBUG
    )
endif()

