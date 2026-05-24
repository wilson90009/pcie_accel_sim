cmake_minimum_required(VERSION 3.20)

project(pcie_accelerator_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(pcie_accelerator_sim
    src/main.cpp
    src/accelerator_device.cpp
    src/firmware_driver.cpp
    src/pcie.cpp
    src/system_memory.cpp
)

target_include_directories(pcie_accelerator_sim PRIVATE include)

if(MSVC)
    target_compile_options(pcie_accelerator_sim PRIVATE /W4)
else()
    target_compile_options(pcie_accelerator_sim PRIVATE -Wall -Wextra -pedantic)
endif()
