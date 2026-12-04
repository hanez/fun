add_executable(fun_checkout checkout.c)
target_link_libraries(fun_checkout PRIVATE fun_core)
target_compile_definitions(fun_checkout PRIVATE
  CHECKOUT_SCRIPT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
