# Scriptable checkout example

This mock checkout embeds Fun in a C application. The host supplies a $75 cart
subtotal, runs `discount.fun` to calculate a discount, then runs `receipt.fun`
to format the receipt. Both scripts run in the checkout process.

From the Fun source root, build and install Fun, then configure the checkout
as a standalone project. On Linux, the install prefix below places Fun’s
public headers in `/usr/include/fun`.

```sh
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build --target install
cmake -S embedded -B build/embedded
cmake --build build/embedded
./build/embedded/fun_checkout
```

```text
Subtotal: $75.00
Discount: $5.00
Total:    $70.00
```

The executable loads its default scripts from this source directory, using the
path recorded by CMake. Edit either script without rebuilding, or supply
replacement paths at launch.

```sh
./build/embedded/fun_checkout custom-discount.fun custom-receipt.fun
```

The host links to `fun_core`. It compiles each script with
`parse_file_to_bytecode()` and executes it with `vm_run()` on the same VM.
The scripts receive integer amounts in cents through Fun's `env()` built-in.

- `discount.fun` reads `FUN_CHECKOUT_SUBTOTAL_CENTS` and calls `print()` once
  with an integer discount. The host enables `vm->capture_output`, reads the
  original typed value from the output buffer, and checks that it is between
  zero and the subtotal.
- `receipt.fun` reads the subtotal, `FUN_CHECKOUT_DISCOUNT_CENTS`, and
  `FUN_CHECKOUT_TOTAL_CENTS`. It formats each amount in Fun and prints the
  receipt. The host displays the captured text with `vm_print_output()`.

The host calls `vm_reset()` before freeing each script's bytecode. Run policies
you trust. They have access to Fun's system built-ins, and some runtime errors
can terminate the host process.

## Using an installed Fun library

In an external CMake project, link your executable to the installed target.

```cmake
find_package(Fun CONFIG REQUIRED)
add_executable(my_app main.c)
target_link_libraries(my_app PRIVATE Fun::fun_core)
```

Include `<fun/parser.h>` and `<fun/vm.h>` as in `checkout.c`. The target supplies the
include path, link dependencies, and VM build settings so your application
uses the same VM layout as the installed library.
