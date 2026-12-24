add_executable(chain_smoke smoke.cpp)
add_test(NAME chain_build_info COMMAND chain_smoke)
set_tests_properties(chain_build_info PROPERTIES PASS_REGULAR_EXPRESSION "chain scaffold")
