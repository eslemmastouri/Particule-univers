cmake_minimum_required(VERSION 3.16)

project(SimulationParticules LANGUAGES CXX)
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING
        "Mode de compilation" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SANITIZE "Activer les sanitizers" OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(SANITIZE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
        add_link_options(-fsanitize=address,undefined)
    else()
        message(FATAL_ERROR
            "SANITIZE necessite GCC ou Clang."
        )
    endif()
endif()

enable_testing()

include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_ok LANGUAGES CXX)

if(ipo_ok)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()

add_subdirectory(src)
add_subdirectory(demo)
add_subdirectory(test)
add_subdirectory(doc)

