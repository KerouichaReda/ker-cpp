set(KER_HEADER_CONTAINER_FILES 

tree.h
dynamic_array.h
)
target_sources(ker INTERFACE ${KER_HEADER_CONTAINER_FILES})
source_group(container "Header Files" FILES ${KER_HEADER_CONTAINER_FILES})
add_custom_target(ker-cpp-container SOURCES ${KER_HEADER_CONTAINER_FILES})