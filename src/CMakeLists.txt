add_library(owl INTERFACE)
add_library(owl::owl ALIAS owl)

target_include_directories(owl INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(owl INTERFACE cxx_std_20)
target_link_libraries(owl INTERFACE owl_protocols)
