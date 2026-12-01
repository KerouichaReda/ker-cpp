set(KER_HEADER_TOKENIZER_FILES 

tokenizer.h

)
target_sources(ker INTERFACE ${KER_HEADER_TOKENIZER_FILES})
source_group(tokenizer "Header Files" FILES ${KER_HEADER_TOKENIZER_FILES})
add_custom_target(ker-cpp-tokenizer SOURCES ${KER_HEADER_TOKENIZER_FILES})