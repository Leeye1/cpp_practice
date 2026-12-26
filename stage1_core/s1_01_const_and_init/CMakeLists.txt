kata_add(
  SOURCES       exercise.cpp
  TESTS         tests.cpp
  STATIC_CHECKS static_checks.cpp
  COMPILE_FAIL  compile_fail/regid_from_integer.cpp
                compile_fail/regid_bool_arithmetic.cpp
                compile_fail/const_pool_write.cpp
)
