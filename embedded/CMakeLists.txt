cmake_minimum_required(VERSION 3.15)
project(fun_checkout LANGUAGES C)

find_package(Fun CONFIG REQUIRED)

add_executable(fun_checkout checkout.c)
target_link_libraries(fun_checkout PRIVATE Fun::fun_core)
target_compile_definitions(fun_checkout PRIVATE
  CHECKOUT_SCRIPT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
