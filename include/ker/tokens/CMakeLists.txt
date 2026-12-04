set(KER_HEADER_TOKENS_FILES 
token.h
tokenizer.h


)
target_sources(ker INTERFACE ${KER_HEADER_TOKENS_FILES})
source_group(tokens "Header Files" FILES ${KER_HEADER_TOKENS_FILES})
add_custom_target(ker-cpp-tokens SOURCES ${KER_HEADER_TOKENS_FILES})