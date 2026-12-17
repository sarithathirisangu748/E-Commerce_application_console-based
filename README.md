# E-Commerce Shopping Management System (C++17)

## Compile
Open a terminal in this folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o ecommerce
```

On Windows MinGW:
```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o ecommerce.exe
.\ecommerce.exe
```

Run from this project folder so the relative `data/` directory is found.

## Default admin
- Email: `admin@shop.com`
- Password: `admin123`

The default account is created automatically on first run if `data/admins.txt` is empty.

## Included features
- Admin/customer registration and login
- Product categories: Electronics, Clothing, Books and General
- Product CRUD, inventory, search and sorting
- Shopping cart, coupon code `SAVE10`, premium-customer discount
- Checkout with simulated UPI/card/cash-on-delivery choices
- Order history, status updates, cancellation and invoice display
- Text-file persistence under `data/`
- Inheritance, abstract classes, virtual functions, templates, operator overloading,
  STL containers/algorithms, static members, const methods and exceptions

## Important educational-project notes
- This is a local console simulation, not a real payment platform.
- Demo credentials are stored as plain text for learning purposes only. Do not use real passwords.
- Card/UPI prompts are simulation labels only; do not enter actual financial details.
- Order cancellation marks an order as cancelled; this demo does not process refunds or automatically restock cancelled orders.
- The application should be launched from the project root folder so `data/` is available.
