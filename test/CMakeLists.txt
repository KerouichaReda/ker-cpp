cmake_minimum_required(VERSION 3.14.0 )

add_executable(test tokenizer/tokenizer_test.cc)

target_link_libraries(test PRIVATE ker::ker )
