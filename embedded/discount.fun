// Apply a $5 discount to carts of at least $50.
subtotal = to_number(env("FUN_CHECKOUT_SUBTOTAL_CENTS"))
discount = 0
if subtotal >= 5000
  discount = 500
print(discount)
