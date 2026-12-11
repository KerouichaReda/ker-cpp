set(KER_HEADER_MEMORY_FILES

shared_ptr.h
unique_ptr.h
default_delete.h
)
target_sources(ker INTERFACE ${KER_HEADER_MEMORY_FILES})
source_group(memory "Header Files" FILES ${KER_HEADER_MEMORY_FILES})
add_custom_target(ker-cpp-memory SOURCES ${KER_HEADER_MEMORY_FILES})