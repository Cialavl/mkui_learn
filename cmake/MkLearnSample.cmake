# =============================================================================
# mklearn_sample(<target> [SOURCES <file...>] [LIBS <target...>] [DEFINES <def...>])
#
# 把一个学习样例建成独立可执行目标：
#   * 默认收集 <样例目录>/src/*.cpp 与 <样例目录>/src/*.cppm（新增/删除文件自动生效）；
#   * .cppm/.ixx 归入 FILE_SET CXX_MODULES 参与模块扫描，其余作为普通翻译单元；
#   * 统一链接 Mk::mkui（mkui SDK 的导入目标），并打开 CXX_SCAN_FOR_MODULES
#     （样例里 import std / import mkui 都靠它拿 BMI）。
#
# 用法（样例目录里唯一的一行 CMakeLists.txt）：
#   mklearn_sample(lesson00)
# 需要额外依赖时：
#   mklearn_sample(lesson07 SOURCES src/main.cpp src/extra.cpp LIBS some::lib DEFINES MKUI_DEBUG)
# =============================================================================
include_guard(GLOBAL)

# 函数体里的 CMAKE_CURRENT_LIST_DIR 会指向调用方目录，脚本路径必须在这里固定下来。
set(MKLEARN_SCRIPT_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(mklearn_sample target)
    cmake_parse_arguments(SAMPLE "" "" "SOURCES;LIBS;DEFINES" ${ARGN})

    if (NOT SAMPLE_SOURCES)
        file(GLOB SAMPLE_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cppm")
    endif ()
    if (NOT SAMPLE_SOURCES)
        message(FATAL_ERROR "样例 ${target} 没有任何源文件：请在 ${CMAKE_CURRENT_SOURCE_DIR}/src 下放 .cpp，或用 SOURCES 显式指定。")
    endif ()

    # 模块接口单元和普通 TU 分流：前者必须进 CXX_MODULES 文件集，CMake 才知道要扫描 BMI。
    set(sample_impls "")
    set(sample_modules "")
    foreach (src IN LISTS SAMPLE_SOURCES)
        get_filename_component(src_ext "${src}" EXT)
        if (src_ext STREQUAL ".cppm" OR src_ext STREQUAL ".ixx")
            list(APPEND sample_modules "${src}")
        else ()
            list(APPEND sample_impls "${src}")
        endif ()
    endforeach ()

    add_executable(${target})
    if (sample_impls)
        target_sources(${target} PRIVATE ${sample_impls})
    endif ()
    if (sample_modules)
        target_sources(${target}
            PUBLIC
                FILE_SET CXX_MODULES
                BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
                FILES ${sample_modules})
    endif ()

    set_target_properties(${target} PROPERTIES
        CXX_SCAN_FOR_MODULES ON)

    target_link_libraries(${target} PRIVATE Mk::mkui ${SAMPLE_LIBS})

    # VS 的 C++ 智能提示（CMake 工程读 File API）看不到 Ninja 构建时才生成的
    # <源文件>.obj.modmap，那里才是 import mkui 的 /reference 来源，
    # 于是 IntelliSense 解析不了模块 → decltype(title())::View 整条链变红。
    # 这里只给一个 /ifcSearchDir：CMake 会把重复的选项合并成 "/ifcSearchDir a b"，
    # 第二个路径会被 cl 当成源文件，所以把所有 IFC 都收进同一个目录。
    # 真实构建仍以 modmap 里的 /reference 为准，两者共存不冲突（已实测）。
    # 注意：必须是 /ifcSearchDir <目录> 的空格形式，/ifcSearchDir:<目录> 会被 cl 忽略。
    if (MKLEARN_ISENSE_IFC_DIR)
        cmake_path(NATIVE_PATH MKLEARN_ISENSE_IFC_DIR NORMALIZE mklearn_isense_ifc_native)
        target_compile_options(${target} PRIVATE /ifcSearchDir "${mklearn_isense_ifc_native}")
        # 汇集动作只需要挂一次：所有样例引用的 BMI 完全相同，多个目标并行构建
        # 同时往暂存目录里写同一批文件没有意义。
        get_property(mklearn_staged GLOBAL PROPERTY MKLEARN_ISENSE_STAGED)
        if (NOT mklearn_staged)
            set_property(GLOBAL PROPERTY MKLEARN_ISENSE_STAGED TRUE)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND "${CMAKE_COMMAND}"
                    "-DMKLEARN_TARGET_DIR=${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${target}.dir"
                    "-DMKLEARN_BUILD_DIR=${CMAKE_BINARY_DIR}"
                    "-DMKLEARN_ISENSE_IFC_DIR=${MKLEARN_ISENSE_IFC_DIR}"
                    -P "${MKLEARN_SCRIPT_DIR}/StageIntellisenseIfc.cmake"
                COMMENT "整理智能提示用的 IFC"
                VERBATIM)
        endif ()
    endif ()

    if (SAMPLE_DEFINES)
        target_compile_definitions(${target} PRIVATE ${SAMPLE_DEFINES})
    endif ()

    message(STATUS "样例 ${target}: ${SAMPLE_SOURCES}")
endfunction()
