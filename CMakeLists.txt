cmake_minimum_required(VERSION 3.30)

project(cpp_practice LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_program(CLANG_FORMAT clang-format)

file(GLOB_RECURSE SOURCES
    src/*.cpp
    src/*.hpp
    src/*.h
)

if(CLANG_FORMAT)

    message(STATUS
        "Found clang-format: ${CLANG_FORMAT}")

    add_custom_target(format
        COMMAND ${CLANG_FORMAT}
        -i
        ${SOURCES}
        COMMENT "Formatting source files"
    )

    add_custom_target(check-format
        COMMAND ${CLANG_FORMAT}
        --dry-run
        --Werror
        ${SOURCES}
        COMMENT "Checking formatting"
    )

endif()

add_executable(functional src/functional.cpp)
add_executable(decorator src/decorator.cpp)