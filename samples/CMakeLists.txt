function(owl_add_sample name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE owl::owl owl_compile_options)
endfunction()

owl_add_sample(Square square/main.cpp)
owl_add_sample(Keyboard keyboard/main.cpp)
