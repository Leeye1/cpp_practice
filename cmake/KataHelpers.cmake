include_guard(GLOBAL)

# =============================================================================
# 1. 全局"硬裁判"编译选项：所有题目、裁判、编译期检查都会继承
# =============================================================================
add_library(katas_flags INTERFACE)
add_library(katas::flags ALIAS katas_flags)

target_compile_features(katas_flags INTERFACE cxx_std_20)
target_compile_options(katas_flags INTERFACE
  -Wall -Wextra -Wpedantic -Werror
  -O1 -g -fno-omit-frame-pointer
  -fsanitize=address,undefined
  # UBSan 默认只"打印并继续"；这里让它第一次报错就终止进程，测试才会真正失败。
  -fno-sanitize-recover=all)
target_link_options(katas_flags INTERFACE -fsanitize=address,undefined)
target_include_directories(katas_flags INTERFACE "${PROJECT_SOURCE_DIR}/common")

get_property(_katas_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

# -----------------------------------------------------------------------------
# 内部：让 CTest 通过 `cmake --build --target <tgt>` 检查某个 EXCLUDE_FROM_ALL 目标
# 能否编译。所有这类测试共享同一把 RESOURCE_LOCK，避免 `ctest -j` 时并发写同一棵
# 构建树。
# -----------------------------------------------------------------------------
function(_kata_build_test test_name target labels)
  set(cmd "${CMAKE_COMMAND}" --build "${CMAKE_BINARY_DIR}" --target ${target})
  if(_katas_multi_config)
    list(APPEND cmd --config $<CONFIG>)
  endif()
  add_test(NAME ${test_name} COMMAND ${cmd})
  set_tests_properties(${test_name} PROPERTIES
    RESOURCE_LOCK katas_build_tree
    TIMEOUT 300
    LABELS "${labels}")
endfunction()

# -----------------------------------------------------------------------------
# 内部：解析裁判文件路径。
# SOLUTIONS 模式下把裁判复制到构建目录，这样它里面的 #include "exercise.hpp"
# 不会命中"同目录下的题面头文件"，而是按 -I 顺序命中 solutions/ 中的参考解。
# -----------------------------------------------------------------------------
function(_kata_judge_sources out_var)
  set(result "")
  foreach(file IN LISTS ARGN)
    set(src "${CMAKE_CURRENT_SOURCE_DIR}/${file}")
    if(NOT EXISTS "${src}")
      message(FATAL_ERROR "[katas] 找不到裁判文件: ${src}")
    endif()
    if(KATAS_USE_SOLUTIONS)
      set(dst "${CMAKE_CURRENT_BINARY_DIR}/judge/${file}")
      configure_file("${src}" "${dst}" COPYONLY)
      list(APPEND result "${dst}")
    else()
      list(APPEND result "${src}")
    endif()
  endforeach()
  set(${out_var} "${result}" PARENT_SCOPE)
endfunction()

# =============================================================================
# 2. kata_add(): 每道题的 CMakeLists.txt 只需调用一次
#
#   kata_add(
#     SOURCES       exercise.cpp            # 学员要改的 .cpp（可省略：纯头文件题）
#     TESTS         tests.cpp               # 运行期裁判（ASan/UBSan + 断言 + Tracked）
#     STATIC_CHECKS static_checks.cpp       # 编译期裁判：static_assert / concepts（必须能编译）
#     STATIC_CHECK_OPTIONS -Wsuggest-override  # 只加给 STATIC_CHECKS 的额外编译选项
#     COMPILE_FAIL  compile_fail/foo.cpp    # 编译失败裁判（每个文件生成 control + probe 两个测试）
#   )
#
# 生成的 CTest 测试（<kata> = 目录名）：
#   <kata>.tests                      运行期裁判
#   <kata>.static_checks              cmake --build 必须成功
#   <kata>.compile_fail.<n>.control   不定义 KATA_COMPILE_FAIL，必须编译成功（防止"因为别的错误而失败"）
#   <kata>.compile_fail.<n>           定义 KATA_COMPILE_FAIL，必须编译失败（WILL_FAIL TRUE）
# 标签（ctest -L）：stageN、<kata>、runtime / static / compile_fail
# =============================================================================
function(kata_add)
  cmake_parse_arguments(PARSE_ARGV 0 K
    "" "" "SOURCES;TESTS;STATIC_CHECKS;STATIC_CHECK_OPTIONS;COMPILE_FAIL")
  if(K_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "[katas] kata_add: 未知参数 ${K_UNPARSED_ARGUMENTS}")
  endif()

  get_filename_component(kata "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
  file(RELATIVE_PATH rel "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
  string(REGEX MATCH "^stage[0-9]+" stage_label "${rel}")
  set(labels "${stage_label};${kata}")

  if(KATAS_USE_SOLUTIONS)
    set(impl_dir "${PROJECT_SOURCE_DIR}/solutions/${rel}")
    if(NOT IS_DIRECTORY "${impl_dir}")
      message(FATAL_ERROR "[katas] SOLUTIONS 模式下找不到参考解目录: ${impl_dir}")
    endif()
  else()
    set(impl_dir "${CMAKE_CURRENT_SOURCE_DIR}")
  endif()

  # ---- 头文件 + 全局选项（编译期裁判只依赖它，不依赖 .cpp 能否编译）----
  add_library(${kata}_headers INTERFACE)
  target_include_directories(${kata}_headers INTERFACE "${impl_dir}")
  if(KATAS_USE_SOLUTIONS)
    # 题目自带、学员不应修改的辅助头文件（如 fake_driver.hpp）仍从题目目录取。
    target_include_directories(${kata}_headers INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
  endif()
  target_link_libraries(${kata}_headers INTERFACE katas::flags)

  # ---- 题面实现 ----
  set(impl_target ${kata}_headers)
  if(K_SOURCES)
    set(impl_sources "")
    foreach(s IN LISTS K_SOURCES)
      if(NOT EXISTS "${impl_dir}/${s}")
        message(FATAL_ERROR "[katas] 找不到实现文件: ${impl_dir}/${s}")
      endif()
      list(APPEND impl_sources "${impl_dir}/${s}")
    endforeach()
    add_library(${kata}_impl STATIC ${impl_sources})
    target_link_libraries(${kata}_impl PUBLIC ${kata}_headers)
    set(impl_target ${kata}_impl)
  endif()

  # ---- 运行期裁判 ----
  if(K_TESTS)
    _kata_judge_sources(test_sources ${K_TESTS})
    add_executable(${kata}_tests ${test_sources})
    target_link_libraries(${kata}_tests PRIVATE ${impl_target})
    add_test(NAME ${kata}.tests COMMAND ${kata}_tests)
    set_tests_properties(${kata}.tests PROPERTIES
      LABELS "${labels};runtime"
      TIMEOUT 60)
  endif()

  # ---- 编译期裁判：必须能编译 ----
  if(K_STATIC_CHECKS)
    _kata_judge_sources(check_sources ${K_STATIC_CHECKS})
    add_library(${kata}_static_checks OBJECT EXCLUDE_FROM_ALL ${check_sources})
    target_link_libraries(${kata}_static_checks PRIVATE ${kata}_headers)
    if(K_STATIC_CHECK_OPTIONS)
      target_compile_options(${kata}_static_checks PRIVATE ${K_STATIC_CHECK_OPTIONS})
    endif()
    _kata_build_test(${kata}.static_checks ${kata}_static_checks "${labels};static")
  endif()

  # ---- 编译失败裁判：control 必须编译成功，probe 必须编译失败 ----
  foreach(cf IN LISTS K_COMPILE_FAIL)
    get_filename_component(cf_name "${cf}" NAME_WE)
    _kata_judge_sources(cf_source ${cf})

    set(ctl ${kata}_cf_${cf_name}_control)
    add_library(${ctl} OBJECT EXCLUDE_FROM_ALL ${cf_source})
    target_link_libraries(${ctl} PRIVATE ${kata}_headers)

    set(probe ${kata}_cf_${cf_name})
    add_library(${probe} OBJECT EXCLUDE_FROM_ALL ${cf_source})
    target_link_libraries(${probe} PRIVATE ${kata}_headers)
    target_compile_definitions(${probe} PRIVATE KATA_COMPILE_FAIL=1)

    _kata_build_test(${kata}.compile_fail.${cf_name}.control ${ctl} "${labels};compile_fail")
    _kata_build_test(${kata}.compile_fail.${cf_name} ${probe} "${labels};compile_fail")
    set_tests_properties(${kata}.compile_fail.${cf_name} PROPERTIES
      WILL_FAIL TRUE
      DEPENDS ${kata}.compile_fail.${cf_name}.control)
  endforeach()
endfunction()
