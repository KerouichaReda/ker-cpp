cmake_minimum_required(VERSION 3.14.0)


find_package(GTest CONFIG REQUIRED)

set(TEST_SOURCE_FILE
  tokenizer/tokenizer_test.cc
  memory/unique_ptr_test.cc
  main.cc
)

add_executable(ker_tests ${TEST_SOURCE_FILE})

target_link_libraries(ker_tests PRIVATE
  GTest::gtest
  GTest::gmock
  ker::ker
)

enable_testing()
add_test(
  NAME ker_test
  COMMAND tests
)

include(GoogleTest)
gtest_discover_tests(ker_tests)