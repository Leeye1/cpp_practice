kata_add(SOURCES exercise.cpp TESTS tests.cpp STATIC_CHECKS static_checks.cpp)
target_link_libraries(m2_local_optimization_impl PUBLIC m1_ir_cfg_impl)
