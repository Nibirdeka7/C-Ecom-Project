# 🛍️ ShopNova — C++ OOP E-Commerce Platform

A full-featured e-commerce platform inspired by Amazon/Flipkart, built entirely in **C++17** using **Object-Oriented Programming** principles, with a complete web-based GUI frontend.

---

## 📁 Project Structure

```
ecommerce/
├── include/
│   ├── User.h        — Abstract base User class
│   ├── Product.h     — Product hierarchy (Electronics, Clothing, Books)
│   ├── Order.h       — Cart, Order, Payment classes
│   ├── Roles.h       — Customer, Seller, Admin derived classes
│   └── Platform.h    — Singleton platform engine
├── src/
│   └── main.cpp      — CLI application entry point
├── frontend/
│   └── index.html    — Full interactive web GUI
└── shopnova          — Compiled binary (Linux/macOS)
```

---

## 🏗️ OOP Concepts Used

| Concept | Where Used |
|---|---|
| **Abstraction** | `User` abstract base class with pure virtual methods |
| **Encapsulation** | All classes have private/protected members with public getters/setters |
| **Inheritance** | `Customer`, `Seller`, `Admin` extend `User`; `Electronics`, `Clothing`, `Books` extend `Product` |
| **Polymorphism** | Virtual `showDashboard()`, `display()`, `getType()` methods |
| **Singleton** | `Platform` class — one global store instance |
| **Composition** | `Cart` contains `CartItem` objects; `Order` contains `OrderItem` |
| **Templates/STL** | `std::vector`, `std::unique_ptr`, `std::map` throughout |
| **Exception Handling** | `std::runtime_error` for business logic violations |

---

## 👥 User Roles & Credentials

### 🔑 Admin
- **Email:** `admin@shopnova.com` / **Password:** `admin123`
- Full platform control: user management, seller verification, product moderation, order updates, analytics

### 🏪 Seller
- **Email:** `ravi@seller.com` / **Password:** `pass123`
- Manage products, view orders, update prices/discounts/stock, track revenue

### 👤 Customer
- **Email:** `arjun@gmail.com` / **Password:** `pass123`
- Browse, search, add to cart, checkout, track orders, manage wishlist, wallet, reward points

---

## ✨ Features

### Customer Features
- 🔍 Product search and category browsing
- 🛒 Cart with quantity management
- 💳 Multiple payment methods (COD, UPI, Card, Net Banking, Wallet)
- 📦 Order placement and real-time tracking
- ❤️ Wishlist management
- 🏷️ Coupon code system (SAVE100, NEWUSER, FLAT50)
- 💰 Wallet balance and reward points
- 🏆 Membership tiers (Bronze → Silver → Gold → Platinum)
- 🔔 Notification system

### Seller Features
- 📊 Revenue and analytics dashboard
- 🛍️ Product listing and management
- 💲 Price and discount updates
- 📦 Stock management
- 🚚 Order status updates
- ✅ Seller verification badge

### Admin Features
- 📊 Platform-wide statistics
- 👥 User and seller management
- ✅ Seller verification
- 🛍️ Product moderation (activate/deactivate)
- 📦 Order management and status updates
- 🏷️ Coupon management
- 📋 Action logging

---

## 🚀 Running the CLI Application

### Compile
```bash
g++ -std=c++17 -Wall -o shopnova src/main.cpp -I include
```

### Run
```bash
./shopnova
```

### Quick Test Flow
1. Login as customer: `arjun@gmail.com` / `pass123`
2. Browse products (option 1)
3. Add product to cart (option 5) — enter Product ID and quantity
4. View cart (option 4)
5. Checkout (option 7) — select payment method
6. View orders (option 8)

---

## 🌐 Running the Web GUI

Simply open `frontend/index.html` in any modern browser — no server required!

The GUI is a self-contained single-page application with:
- Full product catalog with rich cards
- Working cart, checkout, and order flow
- Customer, Seller, and Admin dashboards
- Real-time search and filtering
- Responsive design for all screen sizes

---

## 🧱 Class Architecture

```
User (Abstract)
├── Customer  → Cart, Wishlist, Addresses, Orders, Wallet, RewardPoints
├── Seller    → Store, Products, Revenue, Rating, Verification
└── Admin     → AdminLevel, ActionLog, Department

Product (Abstract)
├── Electronics  → Warranty, Specifications
├── Clothing     → Sizes, Colors, Material
└── Books        → Author, ISBN, Publisher

Order
├── OrderItem    → ProductId, Name, Price, Qty
└── Payment      → Method, Status, TransactionId

Cart
└── CartItem     → Product*, Quantity, Size, Color

Platform (Singleton)
├── Manages all users, products, orders, coupons
├── Handles auth, search, checkout, notifications
└── Provides stats and reports
```

---

## 📦 Product Categories

| Category | Examples | Seller |
|---|---|---|
| Electronics | Samsung Galaxy S24, iPhone 15, Sony XM5, Dell XPS | RaviTech Store |
| Clothing | Levi's Jeans, Nike T-Shirt, Woodland Jacket | Fashion Hub India |
| Books | Clean Code, The Alchemist | The Book World |

---

## 🏷️ Coupon Codes

| Code | Discount | Min Order | Max Savings |
|---|---|---|---|
| `SAVE100` | 10% | ₹500 | ₹100 |
| `NEWUSER` | 15% | ₹300 | ₹200 |
| `FLAT50` | 5% | ₹999 | ₹50 |

---

## 🛠️ Technical Stack

- **Backend Logic:** C++17 with OOP
- **Frontend:** Vanilla HTML5 + CSS3 + JavaScript (no framework, no build step)
- **Fonts:** Syne (headings) + DM Sans (body) via Google Fonts
- **Design:** Dark theme, custom design system with CSS variables
- **Storage:** In-memory (browser JS objects mirroring C++ Platform singleton)

---

*Built with ❤️ as a demonstration of C++ OOP principles applied to real-world software architecture.*
