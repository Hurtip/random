cmake_minimum_required(VERSION 3.16)

project(
    HurtipRandom
    VERSION 0.1.0
    DESCRIPTION "Independent random library for Hurtip"
    LANGUAGES CXX
)

option(
    HURTIP_RANDOM_ENABLE_SANITIZERS
    "Enable AddressSanitizer and UndefinedBehaviorSanitizer"
    OFF
)

add_library(hurtip_random STATIC
    src/random.cpp
)

add_library(Hurtip::Random ALIAS hurtip_random)

target_compile_features(hurtip_random PUBLIC cxx_std_17)

set_target_properties(hurtip_random PROPERTIES
    CXX_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(hurtip_random PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(MSVC)
    target_compile_options(hurtip_random PRIVATE
        /W4
        /permissive-
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(hurtip_random PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()

if(HURTIP_RANDOM_ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT MSVC)
        target_compile_options(hurtip_random PUBLIC
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )

        target_link_options(hurtip_random PUBLIC
            -fsanitize=address,undefined
        )
    else()
        message(FATAL_ERROR
            "Sanitizers are not supported by this configuration."
        )
    endif()
endif()

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
