add_executable(hurtip_random_tests
    random_tests.cpp
)

target_link_libraries(hurtip_random_tests PRIVATE
    Hurtip::Random
)

set_target_properties(hurtip_random_tests PROPERTIES
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(hurtip_random_tests PRIVATE
        /W4
        /permissive-
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(hurtip_random_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
endif()

add_test(
    NAME hurtip_random_tests
    COMMAND hurtip_random_tests
)
