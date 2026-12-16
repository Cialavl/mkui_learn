# =============================================================================
# 样例自动发现：samples/ 下每个含 CMakeLists.txt 的子目录 = 一个可执行目标。
#
#   samples/lesson00_empty_window/CMakeLists.txt   →  mklearn_sample(lesson00)
#   samples/lesson00_empty_window/src/main.cpp     →  自动收集（src/*.cpp + src/*.cppm）
#
# 目录名以 _ 或 . 开头的会被跳过（留给模板/临时草稿），新增目录无需改本文件。
# =============================================================================

file(GLOB MKLEARN_SAMPLE_DIRS CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/*")
list(SORT MKLEARN_SAMPLE_DIRS)

set(MKLEARN_SAMPLE_COUNT 0)
foreach (sample_dir IN LISTS MKLEARN_SAMPLE_DIRS)
    if (NOT IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${sample_dir}")
        continue()
    endif ()
    if (sample_dir MATCHES "^[_.]")
        message(STATUS "跳过 samples/${sample_dir}（以 _ 或 . 开头，视为模板/草稿）")
        continue()
    endif ()
    if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${sample_dir}/CMakeLists.txt")
        message(WARNING "samples/${sample_dir} 缺少 CMakeLists.txt，已跳过")
        continue()
    endif ()

    add_subdirectory("${sample_dir}")
    math(EXPR MKLEARN_SAMPLE_COUNT "${MKLEARN_SAMPLE_COUNT} + 1")
endforeach ()

if (MKLEARN_SAMPLE_COUNT EQUAL 0)
    message(STATUS "samples/：还没有样例（新建子目录 + CMakeLists.txt 后自动接入构建）")
else ()
    message(STATUS "samples/：共 ${MKLEARN_SAMPLE_COUNT} 个可执行样例")
endif ()
