// Format the amounts supplied by the checkout host.
fun money(cents)
  remainder = cents % 100
  dollars = (cents - remainder) / 100
  fraction = to_string(remainder)
  if remainder < 10
    fraction = "0" + fraction
  return "$" + to_string(dollars) + "." + fraction

print("Subtotal: " + money(to_number(env("FUN_CHECKOUT_SUBTOTAL_CENTS"))))
print("Discount: " + money(to_number(env("FUN_CHECKOUT_DISCOUNT_CENTS"))))
print("Total:    " + money(to_number(env("FUN_CHECKOUT_TOTAL_CENTS"))))
