cmake_minimum_required(VERSION 4.5)
project(mkui_learn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_compile_options(/utf-8 /Zc:preprocessor /DNOMINMAX /EHsc /bigobj)

# 所有课程共用正式安装的 Release /MT SDK。
set(MKUI_ROOT "C:/Cpp_Libs/mt/lib/Release/mkui" CACHE PATH "MKUI SDK 安装前缀")
set(mkui_DIR "${MKUI_ROOT}/lib/cmake/mkui")
set(SDL3_DIR "C:/Cpp_Libs/mt/lib/Release/SDL3/cmake" CACHE PATH "SDL3 CMake 包")
set(Vulkan_ROOT "C:/VulkanSDK/1.4.363.1" CACHE PATH "Vulkan SDK")
find_package(mkui CONFIG REQUIRED NO_DEFAULT_PATH)
message(STATUS "MKUI SDK: ${mkui_DIR}")

set(MKLEARN_BIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build/bin" CACHE PATH "课程程序目录")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${MKLEARN_BIN_DIR}")
set(MKLEARN_ISENSE_IFC_DIR "${CMAKE_BINARY_DIR}/isense/ifc" CACHE PATH "智能提示 IFC 目录")
file(MAKE_DIRECTORY "${MKLEARN_ISENSE_IFC_DIR}")
include(cmake/MkLearnSample.cmake)
add_subdirectory(samples)
