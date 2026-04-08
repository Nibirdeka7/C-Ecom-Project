#include "./Platform.h"
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

// ============================================================
//  UTILITY
// ============================================================
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getInt(const std::string& prompt) {
    int val;
    std::cout << prompt;
    while (!(std::cin >> val)) { clearInput(); std::cout << "  Enter a number: "; }
    clearInput();
    return val;
}

std::string getString(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::getline(std::cin, val);
    return val;
}

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(50, '=') << "\n";
    std::cout << "   " << title << "\n";
    std::cout << std::string(50, '=') << "\n";
}

void printDivider() { std::cout << std::string(50, '-') << "\n"; }

// ============================================================
//  DISPLAY HELPERS
// ============================================================
void showProducts(const std::vector<Product*>& prods) {
    if (prods.empty()) { std::cout << "  No products found.\n"; return; }
    std::cout << std::left
              << std::setw(4)  << "ID"
              << std::setw(30) << "Name"
              << std::setw(12) << "Price"
              << std::setw(10) << "Stock"
              << std::setw(10) << "Rating"
              << "\n";
    printDivider();
    for (auto p : prods) {
        std::cout << std::setw(4)  << p->getId()
                  << std::setw(30) << p->getName().substr(0,28)
                  << "₹" << std::setw(11) << std::fixed << std::setprecision(0) << p->getDiscountedPrice()
                  << std::setw(10) << p->getStock()
                  << std::setw(10) << std::setprecision(1) << p->getAverageRating()
                  << "\n";
    }
}

// ============================================================
//  CUSTOMER MENU
// ============================================================
void customerMenu(Customer* customer, Platform* p) {
    while (true) {
        printHeader("CUSTOMER PANEL - " + customer->getName());
        auto notifs = p->getNotifications(customer->getId());
        if (!notifs.empty())
            std::cout << "  🔔 " << notifs.size() << " unread notification(s)\n";
        std::cout << "  1. Browse All Products\n"
                  << "  2. Search Products\n"
                  << "  3. Browse by Category\n"
                  << "  4. View Cart\n"
                  << "  5. Add Product to Cart\n"
                  << "  6. Remove from Cart\n"
                  << "  7. Checkout / Place Order\n"
                  << "  8. My Orders\n"
                  << "  9. Cancel Order\n"
                  << " 10. My Profile / Wallet\n"
                  << " 11. View Notifications\n"
                  << "  0. Logout\n";
        int ch = getInt("Choice: ");
        switch (ch) {
            case 1: {
                printHeader("ALL PRODUCTS");
                std::vector<Product*> prods;
                for (auto& prod : p->getAllProducts()) prods.push_back(prod.get());
                showProducts(prods);
                break;
            }
            case 2: {
                std::string q = getString("Search: ");
                auto results = p->searchProducts(q);
                printHeader("SEARCH RESULTS");
                showProducts(results);
                break;
            }
            case 3: {
                std::cout << "  1. Electronics  2. Clothing  3. Books\n";
                int cat = getInt("Category: ");
                std::string catStr = (cat==1) ? "Electronics" : (cat==2) ? "Clothing" : "Books";
                auto prods = p->getProductsByCategory(catStr);
                printHeader(catStr);
                showProducts(prods);
                break;
            }
            case 4:
                customer->getCart().display();
                break;
            case 5: {
                int pid = getInt("Product ID: ");
                int qty = getInt("Quantity: ");
                Product* prod = p->getProductById(pid);
                if (!prod) { std::cout << "Product not found.\n"; break; }
                if (prod->getStock() < qty) { std::cout << "Not enough stock.\n"; break; }
                customer->getCart().addItem(prod, qty);
                std::cout << "✅ Added to cart!\n";
                break;
            }
            case 6: {
                customer->getCart().display();
                int pid = getInt("Product ID to remove: ");
                customer->getCart().removeItem(pid);
                std::cout << "Removed from cart.\n";
                break;
            }
            case 7: {
                customer->getCart().display();
                if (customer->getCart().isEmpty()) break;
                auto* addr = customer->getDefaultAddress();
                if (!addr) {
                    std::cout << "No address on file. Add one first.\n"; break;
                }
                std::cout << "Deliver to: " << addr->toString() << "\n";
                std::cout << "Payment:\n  1.COD  2.UPI  3.Card  4.Wallet\n";
                int pm = getInt("Method: ");
                PaymentMethod method = (pm==2) ? PaymentMethod::UPI :
                                       (pm==3) ? PaymentMethod::CARD :
                                       (pm==4) ? PaymentMethod::WALLET :
                                                 PaymentMethod::COD;
                try {
                    Order* order = p->placeOrder(customer, *addr, method);
                    std::cout << "🎉 Order placed! ID: " << order->getId()
                              << " | ₹" << order->getTotalAmount() << "\n";
                    std::cout << "Tracking ID: " << order->getTrackingId() << "\n";
                } catch (std::exception& e) {
                    std::cout << "❌ " << e.what() << "\n";
                }
                break;
            }
            case 8: {
                printHeader("MY ORDERS");
                auto orders = p->getOrdersByCustomer(customer->getId());
                if (orders.empty()) { std::cout << "No orders yet.\n"; break; }
                for (auto* o : orders) {
                    std::cout << "  #" << o->getId()
                              << " | ₹" << o->getTotalAmount()
                              << " | " << o->statusString()
                              << " | " << o->getOrderDate();
                }
                break;
            }
            case 9: {
                int oid = getInt("Order ID: ");
                if (p->cancelOrder(oid, customer->getId()))
                    std::cout << "✅ Order cancelled.\n";
                else
                    std::cout << "❌ Cannot cancel order.\n";
                break;
            }
            case 10: {
                printHeader("MY PROFILE");
                std::cout << "Name:  " << customer->getName() << "\n"
                          << "Email: " << customer->getEmail() << "\n"
                          << "Phone: " << customer->getPhone() << "\n"
                          << "Tier:  " << customer->getMembershipTier() << "\n"
                          << "Wallet:₹" << customer->getWalletBalance() << "\n"
                          << "Points:" << customer->getRewardPoints() << "\n";
                break;
            }
            case 11: {
                auto notifList = p->getNotifications(customer->getId());
                printHeader("NOTIFICATIONS");
                for (auto* n : notifList) {
                    std::cout << "  [" << n->type << "] " << n->message << "\n";
                    n->isRead = true;
                }
                break;
            }
            case 0: return;
        }
    }
}

// ============================================================
//  SELLER MENU
// ============================================================
void sellerMenu(Seller* seller, Platform* p) {
    while (true) {
        printHeader("SELLER PANEL - " + seller->getStoreName());
        std::cout << "  1. My Products\n"
                  << "  2. Add Product\n"
                  << "  3. Update Product Price\n"
                  << "  4. Set Product Discount\n"
                  << "  5. Update Stock\n"
                  << "  6. View Orders\n"
                  << "  7. Update Order Status\n"
                  << "  8. Dashboard Stats\n"
                  << "  0. Logout\n";
        int ch = getInt("Choice: ");
        switch (ch) {
            case 1: {
                auto prods = p->getProductsBySeller(seller->getId());
                printHeader("MY PRODUCTS");
                showProducts(prods);
                break;
            }
            case 2: {
                printHeader("ADD PRODUCT");
                std::string name  = getString("Product Name: ");
                std::string desc  = getString("Description: ");
                std::string brand = getString("Brand: ");
                double price      = getInt("Price (₹): ");
                int stock         = getInt("Stock: ");
                int warranty      = getInt("Warranty (months): ");
                auto prod = std::make_unique<Electronics>(
                    1, name, desc, brand, price, stock,
                    seller->getId(), seller->getStoreName(), warranty);
                int pid = p->addProduct(std::move(prod));
                seller->addProductId(pid);
                std::cout << "✅ Product added with ID: " << pid << "\n";
                break;
            }
            case 3: {
                int pid   = getInt("Product ID: ");
                double np = getInt("New Price (₹): ");
                Product* prod = p->getProductById(pid);
                if (prod && prod->getSellerId() == seller->getId()) {
                    prod->setPrice(np);
                    std::cout << "✅ Price updated.\n";
                } else std::cout << "❌ Product not found.\n";
                break;
            }
            case 4: {
                int pid    = getInt("Product ID: ");
                int disc   = getInt("Discount %: ");
                Product* prod = p->getProductById(pid);
                if (prod && prod->getSellerId() == seller->getId()) {
                    prod->setDiscount(disc);
                    std::cout << "✅ Discount set.\n";
                } else std::cout << "❌ Product not found.\n";
                break;
            }
            case 5: {
                int pid   = getInt("Product ID: ");
                int stock = getInt("New Stock: ");
                Product* prod = p->getProductById(pid);
                if (prod && prod->getSellerId() == seller->getId()) {
                    prod->setStock(stock);
                    std::cout << "✅ Stock updated.\n";
                } else std::cout << "❌ Product not found.\n";
                break;
            }
            case 6: {
                printHeader("ORDERS");
                for (auto& o : p->getAllOrders()) {
                    for (auto& item : o->getItems()) {
                        Product* prod = p->getProductById(item.productId);
                        if (prod && prod->getSellerId() == seller->getId()) {
                            std::cout << "Order #" << o->getId()
                                      << " | " << item.productName
                                      << " x" << item.quantity
                                      << " | " << o->statusString() << "\n";
                            break;
                        }
                    }
                }
                break;
            }
            case 7: {
                int oid = getInt("Order ID: ");
                std::cout << "  1.Confirmed  2.Shipped  3.Delivered\n";
                int st  = getInt("New Status: ");
                OrderStatus ns = (st==1) ? OrderStatus::CONFIRMED :
                                 (st==2) ? OrderStatus::SHIPPED :
                                           OrderStatus::DELIVERED;
                if (p->updateOrderStatus(oid, ns))
                    std::cout << "✅ Status updated.\n";
                else
                    std::cout << "❌ Order not found.\n";
                break;
            }
            case 8:
                seller->showDashboard();
                break;
            case 0: return;
        }
    }
}

// ============================================================
//  ADMIN MENU
// ============================================================
void adminMenu(Admin* admin, Platform* p) {
    while (true) {
        printHeader("ADMIN PANEL - " + admin->getName());
        auto stats = p->getStats();
        std::cout << "  Users:" << stats.totalUsers << " | Sellers:" << stats.totalSellers
                  << " | Products:" << stats.totalProducts << " | Orders:" << stats.totalOrders
                  << " | Revenue:₹" << (int)stats.totalRevenue << "\n\n";
        std::cout << "  1.  All Users\n"
                  << "  2.  All Sellers\n"
                  << "  3.  All Products\n"
                  << "  4.  All Orders\n"
                  << "  5.  Verify Seller\n"
                  << "  6.  Toggle Product Status\n"
                  << "  7.  Toggle User Status\n"
                  << "  8.  Platform Stats\n"
                  << "  9.  Update Order Status\n"
                  << "  0.  Logout\n";
        int ch = getInt("Choice: ");
        switch (ch) {
            case 1:
                printHeader("ALL CUSTOMERS");
                for (auto& c : p->getCustomers())
                    c->display();
                break;
            case 2:
                printHeader("ALL SELLERS");
                for (auto& s : p->getSellers()) {
                    s->display();
                    std::cout << "   Store: " << s->getStoreName()
                              << " | Verified: " << s->getIsVerified() << "\n";
                }
                break;
            case 3: {
                printHeader("ALL PRODUCTS");
                std::vector<Product*> all;
                for (auto& pr : p->getAllProducts()) all.push_back(pr.get());
                showProducts(all);
                break;
            }
            case 4:
                printHeader("ALL ORDERS");
                for (auto& o : p->getAllOrders())
                    std::cout << "  #" << o->getId()
                              << " | " << o->getCustomerName()
                              << " | ₹" << o->getTotalAmount()
                              << " | " << o->statusString() << "\n";
                break;
            case 5: {
                int sid = getInt("Seller ID: ");
                p->verifySeller(sid, true);
                admin->logAction("Verified seller " + std::to_string(sid));
                std::cout << "✅ Seller verified.\n";
                break;
            }
            case 6: {
                int pid = getInt("Product ID: ");
                p->toggleProductStatus(pid);
                admin->logAction("Toggled product " + std::to_string(pid));
                std::cout << "✅ Done.\n";
                break;
            }
            case 7: {
                int uid = getInt("User ID: ");
                p->toggleUserStatus(uid);
                admin->logAction("Toggled user " + std::to_string(uid));
                std::cout << "✅ Done.\n";
                break;
            }
            case 8: {
                printHeader("PLATFORM STATS");
                auto s = p->getStats();
                std::cout << "Total Customers:  " << s.totalUsers << "\n"
                          << "Total Sellers:    " << s.totalSellers << "\n"
                          << "Total Products:   " << s.totalProducts << "\n"
                          << "Total Orders:     " << s.totalOrders << "\n"
                          << "Pending Orders:   " << s.pendingOrders << "\n"
                          << "Total Revenue:    ₹" << std::fixed << std::setprecision(2) << s.totalRevenue << "\n";
                break;
            }
            case 9: {
                int oid = getInt("Order ID: ");
                std::cout << "  1.Pending 2.Confirmed 3.Shipped 4.Delivered 5.Cancelled\n";
                int st = getInt("Status: ");
                OrderStatus ns;
                switch(st) {
                    case 1: ns = OrderStatus::PENDING;   break;
                    case 2: ns = OrderStatus::CONFIRMED; break;
                    case 3: ns = OrderStatus::SHIPPED;   break;
                    case 4: ns = OrderStatus::DELIVERED; break;
                    default: ns = OrderStatus::CANCELLED; break;
                }
                if (p->updateOrderStatus(oid, ns)) std::cout << "✅ Updated.\n";
                else std::cout << "❌ Not found.\n";
                admin->logAction("Updated order " + std::to_string(oid));
                break;
            }
            case 0: return;
        }
    }
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    Platform* platform = Platform::getInstance();
    printHeader("Welcome to " + platform->getPlatformName());
    std::cout << "The C++ OOP E-Commerce Platform\n";

    while (true) {
        printHeader("MAIN MENU");
        std::cout << "  1. Login\n"
                  << "  2. Register as Customer\n"
                  << "  3. Register as Seller\n"
                  << "  0. Exit\n";
        int ch = getInt("Choice: ");

        if (ch == 0) {
            std::cout << "Goodbye! 👋\n";
            break;
        }

        if (ch == 2) {
            std::string name  = getString("Full Name: ");
            std::string email = getString("Email: ");
            std::string phone = getString("Phone: ");
            std::string pwd   = getString("Password: ");
            try {
                Customer* c = platform->registerCustomer(name, email, pwd, phone);
                std::cout << "✅ Registered! Your ID: " << c->getId() << "\n";
            } catch (std::exception& e) {
                std::cout << "❌ " << e.what() << "\n";
            }
            continue;
        }

        if (ch == 3) {
            std::string name  = getString("Full Name: ");
            std::string email = getString("Email: ");
            std::string phone = getString("Phone: ");
            std::string pwd   = getString("Password: ");
            std::string store = getString("Store Name: ");
            Seller* s = platform->registerSeller(name, email, pwd, phone, store);
            std::cout << "✅ Seller account created! ID: " << s->getId() << "\n";
            continue;
        }

        if (ch == 1) {
            std::string email = getString("Email: ");
            std::string pwd   = getString("Password: ");
            User* user = platform->login(email, pwd);
            if (!user) {
                std::cout << "❌ Invalid credentials.\n";
                continue;
            }
            std::cout << "✅ Welcome, " << user->getName() << "!\n";
            switch (user->getRole()) {
                case UserRole::CUSTOMER:
                    customerMenu(dynamic_cast<Customer*>(user), platform);
                    break;
                case UserRole::SELLER:
                    sellerMenu(dynamic_cast<Seller*>(user), platform);
                    break;
                case UserRole::ADMIN:
                    adminMenu(dynamic_cast<Admin*>(user), platform);
                    break;
            }
        }
    }
    return 0;
}
