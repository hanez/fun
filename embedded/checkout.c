/* A checkout application with Fun scripts for pricing and receipts. */
#include <stdio.h>
#include <stdlib.h>

#include <fun/parser.h>
#include <fun/vm.h>

static int publish_cents(const char *name, int cents) {
  char value[32];
  snprintf(value, sizeof(value), "%d", cents);
#ifdef _WIN32
  int status = _putenv_s(name, value);
#else
  int status = setenv(name, value, 1);
#endif
  if (status != 0)
    fprintf(stderr, "Could not pass %s to Fun.\n", name);
  return status;
}

/* Keep the bytecode alive until the host has read the output and reset the VM. */
static Bytecode *run_script(VM *vm, const char *path) {
  Bytecode *script = parse_file_to_bytecode(path);
  if (!script) {
    fprintf(stderr, "Could not compile checkout script: %s\n", path);
    return NULL;
  }

  vm_run(vm, script);
  if (vm->exit_code != 0)
    fprintf(stderr, "Checkout script %s exited with status %d.\n", path, vm->exit_code);
  return script;
}

int main(int argc, char **argv) {
  if (argc > 3) {
    fprintf(stderr, "Usage: %s [discount.fun [receipt.fun]]\n", argv[0]);
    return 1;
  }

  const char *discount_path = argc > 1 ? argv[1] : CHECKOUT_SCRIPT_DIR "/discount.fun";
  const char *receipt_path = argc > 2 ? argv[2] : CHECKOUT_SCRIPT_DIR "/receipt.fun";
  const int subtotal_cents = 7500;
  if (publish_cents("FUN_CHECKOUT_SUBTOTAL_CENTS", subtotal_cents) != 0)
    return 1;

  VM *vm = malloc(sizeof(*vm));
  if (!vm) {
    fputs("Could not allocate the Fun VM.\n", stderr);
    return 1;
  }

  vm_init(vm);
  vm->capture_output = 1;

  int status = 1;
  Bytecode *script = run_script(vm, discount_path);
  if (!script)
    goto cleanup;
  if (vm->exit_code != 0) {
    status = vm->exit_code;
    goto cleanup;
  }

  // Read the integer Value captured by print().
  if (vm->output_count != 1 || vm->output_is_partial[0] ||
      vm->output[0].type != VAL_INT || vm->output[0].i < 0 ||
      vm->output[0].i > subtotal_cents) {
    fputs("Discount policy must print one integer between zero and the subtotal.\n",
          stderr);
    goto cleanup;
  }

  int discount_cents = (int)vm->output[0].i;
  if (publish_cents("FUN_CHECKOUT_DISCOUNT_CENTS", discount_cents) != 0 ||
      publish_cents("FUN_CHECKOUT_TOTAL_CENTS", subtotal_cents - discount_cents) != 0)
    goto cleanup;

  vm_reset(vm);
  bytecode_free(script);
  script = run_script(vm, receipt_path);
  if (script) {
    status = vm->exit_code;
    if (status == 0)
      vm_print_output(vm);
  }

cleanup:
  vm_reset(vm);
  vm_free(vm);
  free(vm);
  if (script)
    bytecode_free(script);
  return status;
}
