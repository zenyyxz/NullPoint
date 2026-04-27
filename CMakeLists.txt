cmake_minimum_required(VERSION 3.10)
project(NullPoint LANGUAGES C CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/encryptor.cpp
    src/crypto.c
    src/bigint.c
)

# Assembly files
set(ASM_SOURCES
    asm/aes_ni.asm
)

# Include directories
include_directories(include)

# Executable
add_executable(NullPoint ${SOURCES} ${ASM_SOURCES})

# Platform specific settings
if(WIN32)
    target_compile_definitions(NullPoint PRIVATE NP_WINDOWS)
else()
    target_compile_definitions(NullPoint PRIVATE NP_LINUX)
    target_link_libraries(NullPoint pthread)
endif()
