# =============================================================================
# StageIntellisenseIfc.cmake -- 汇集智能提示需要的 IFC
#
# 用途：VS 的 C++ 智能提示（EDG 前端）靠 /ifcSearchDir 找模块，按
# "<模块名>.ifc" 命名查找；而 CMake 合成的 BMI 叫
# CMakeFiles/xxx@synth_0.dir/<hash>.bmi，名字对不上，所以按真实构建产出的
# <源文件>.obj.modmap（里面是 -reference "mkui:builder=<路径>.bmi"）复制改名。
# 这样 IntelliSense 用的 IFC 与真实构建同源，不会因为 SDK 里的预编译 IFC 与
# share/mkui/modules 下的源码不同步而解析出不一样的符号。
#
# 由 mklearn_sample() 以 build 后置命令调用：
#   cmake -DMKLEARN_TARGET_DIR=... -DMKLEARN_BUILD_DIR=... -DMKLEARN_ISENSE_IFC_DIR=... -P
#         StageIntellisenseIfc.cmake
# =============================================================================

if (NOT MKLEARN_TARGET_DIR OR NOT MKLEARN_ISENSE_IFC_DIR)
    message(FATAL_ERROR "StageIntellisenseIfc.cmake 需要 -DMKLEARN_TARGET_DIR 与 -DMKLEARN_ISENSE_IFC_DIR")
endif ()

file(GLOB_RECURSE _modmaps "${MKLEARN_TARGET_DIR}/*.obj.modmap")
if (NOT _modmaps)
    message(STATUS "还没有 .modmap，跳过智能提示 IFC 整理")
    return ()
endif ()

file(MAKE_DIRECTORY "${MKLEARN_ISENSE_IFC_DIR}")
get_filename_component(_modmap "${_modmaps}" ABSOLUTE)
get_filename_component(_modmap_dir "${_modmap}" DIRECTORY)

file(READ "${_modmap}" _content)
string(REGEX MATCHALL "-reference \"[^\"]+\"" _refs "${_content}")

set(_copied 0)
set(_missing "")
foreach (_ref IN LISTS _refs)
    string(REGEX MATCH "\"([^=]+)=(.+)\"" _pair "${_ref}")
    set(_name "${CMAKE_MATCH_1}")
    set(_path "${CMAKE_MATCH_2}")
    if (NOT _name OR NOT _path)
        continue ()
    endif ()

    # 分区模块 mkui:builder 在 ifcSearchDir 里按 mkui-builder.ifc 找。
    string(REPLACE ":" "-" _name "${_name}")
    file(TO_CMAKE_PATH "${_path}" _path)

    # modmap 里的相对路径是相对编译时工作目录（构建根）写的。
    set(_src "")
    if (IS_ABSOLUTE "${_path}")
        set(_src "${_path}")
    else ()
        foreach (_base IN ITEMS "${MKLEARN_BUILD_DIR}" "${_modmap_dir}")
            if (EXISTS "${_base}/${_path}")
                set(_src "${_base}/${_path}")
                break ()
            endif ()
        endforeach ()
    endif ()
    if (NOT _src)
        list(APPEND _missing "${_name}")
        continue ()
    endif ()

    set(_dest "${MKLEARN_ISENSE_IFC_DIR}/${_name}.ifc")
    if (EXISTS "${_dest}" AND NOT "${_dest}" IS_NEWER_THAN "${_src}")
        continue ()
    endif ()

    file(COPY_FILE "${_src}" "${_dest}")
    math(EXPR _copied "${_copied} + 1")
endforeach ()

if (_copied GREATER 0)
    message(STATUS "已更新 ${_copied} 个智能提示 IFC（${MKLEARN_ISENSE_IFC_DIR}）")
endif ()
if (_missing)
    message(STATUS "未找到的 BMI：${_missing}")
endif ()
