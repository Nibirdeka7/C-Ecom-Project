#pragma once
#include "Roles.h"
#include "Order.h"
#include "Product.h"
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <memory>

// ============================================================
//  COUPON
// ============================================================
struct Coupon {
    std::string code;
    double      discountPercent;
    double      maxDiscount;
    double      minOrderValue;
    bool        isActive;
    int         usageLimit;
    int         usedCount;
    std::string expiryDate;

    bool isValid(double orderValue) const {
        return isActive && orderValue >= minOrderValue && usedCount < usageLimit;
    }
    double getDiscount(double orderValue) const {
        if (!isValid(orderValue)) return 0;
        double disc = orderValue * discountPercent / 100.0;
        return std::min(disc, maxDiscount);
    }
};

// ============================================================
//  NOTIFICATION
// ============================================================
struct Notification {
    int         userId;
    std::string message;
    std::string type; // "order", "promo", "system"
    bool        isRead;
    std::string timestamp;
};

// ============================================================
//  PLATFORM  (Singleton pattern – one store)
// ============================================================
class Platform {
    static Platform* instance;

    // Data stores
    std::vector<std::unique_ptr<Customer>>  customers;
    std::vector<std::unique_ptr<Seller>>    sellers;
    std::vector<std::unique_ptr<Admin>>     admins;
    std::vector<std::unique_ptr<Product>>   products;
    std::vector<std::unique_ptr<Order>>     orders;
    std::vector<Coupon>                     coupons;
    std::vector<Notification>               notifications;

    int nextUserId    = 1;
    int nextProductId = 1;

    // Platform stats
    double totalRevenue = 0;
    std::string platformName = "ShopNova";

    Platform() { seedData(); }

    void seedData() {
        // Admin
        auto admin = std::make_unique<Admin>(nextUserId++, "Super Admin",
            "admin@shopnova.com", "admin123", "9999999999", 3);
        admins.push_back(std::move(admin));

        // Sellers
        auto s1 = std::make_unique<Seller>(nextUserId++, "Ravi Electronics",
            "ravi@seller.com", "pass123", "9876543210", "RaviTech Store");
        s1->setVerified(true);
        s1->setGST("27AAACR5055K1ZS");
        sellers.push_back(std::move(s1));

        auto s2 = std::make_unique<Seller>(nextUserId++, "Fashion Hub",
            "fashion@seller.com", "pass123", "9123456780", "Fashion Hub India");
        s2->setVerified(true);
        sellers.push_back(std::move(s2));

        auto s3 = std::make_unique<Seller>(nextUserId++, "Book World",
            "books@seller.com", "pass123", "9000000003", "The Book World");
        s3->setVerified(true);
        sellers.push_back(std::move(s3));

        // Customers
        auto c1 = std::make_unique<Customer>(nextUserId++, "Arjun Sharma",
            "arjun@gmail.com", "pass123", "8888888888");
        c1->addAddress({"MG Road, Block 4", "Guwahati", "Assam", "781001", "India"});
        c1->addWallet(500);
        customers.push_back(std::move(c1));

        auto c2 = std::make_unique<Customer>(nextUserId++, "Priya Nair",
            "priya@gmail.com", "pass123", "7777777777");
        c2->addAddress({"Anna Nagar", "Chennai", "Tamil Nadu", "600040", "India"});
        customers.push_back(std::move(c2));

        // Products – Electronics
        addElectronics("Samsung Galaxy S24", "Latest flagship with 200MP camera", "Samsung",
            74999, 50, 2, "RaviTech Store", 12);
        addElectronics("Apple iPhone 15", "A16 Bionic chip, Dynamic Island", "Apple",
            79999, 30, 2, "RaviTech Store", 12);
        addElectronics("Sony WH-1000XM5", "Industry-leading noise cancellation headphones", "Sony",
            29990, 100, 2, "RaviTech Store", 12);
        addElectronics("Dell XPS 15 Laptop", "Intel i9, 32GB RAM, 1TB SSD", "Dell",
            149999, 20, 2, "RaviTech Store", 24);
        addElectronics("LG OLED 55 TV", "4K OLED, Dolby Vision, WebOS", "LG",
            89999, 15, 2, "RaviTech Store", 12);

        // Products – Clothing
        addClothing("Levi's 511 Slim Fit Jeans", "Premium denim, slim fit", "Levi's",
            2999, 200, 3, "Fashion Hub India", "Denim");
        addClothing("Nike Dri-FIT T-Shirt", "Performance running tee", "Nike",
            1499, 300, 3, "Fashion Hub India", "Polyester");
        addClothing("Woodland Leather Jacket", "Genuine leather, winter wear", "Woodland",
            4999, 50, 3, "Fashion Hub India", "Leather");

        // Products – Books
        addBook("Clean Code", "A handbook of agile software craftsmanship", "Pearson",
            499, 500, 4, "The Book World", "Robert C. Martin", "978-0132350884");
        addBook("The Alchemist", "A philosophical novel about following your dreams", "HarperCollins",
            299, 1000, 4, "The Book World", "Paulo Coelho", "978-0062315007");

        // Apply discounts
        products[0]->setDiscount(10);
        products[1]->setDiscount(5);
        products[2]->setDiscount(15);
        products[5]->setDiscount(20);

        // Add reviews
        Review r1{4, "Arjun Sharma", 5, "Amazing phone, super fast!", ""};
        Review r2{4, "Priya Nair",   4, "Great value for money",       ""};
        products[0]->addReview(r1);
        products[0]->addReview(r2);

        // Coupons
        coupons.push_back({"SAVE100",  10, 100, 500,  true, 100, 0, "2025-12-31"});
        coupons.push_back({"NEWUSER",  15, 200, 300,  true,  50, 0, "2025-12-31"});
        coupons.push_back({"FLAT50",    5,  50, 999,  true, 500, 0, "2025-06-30"});

        // Assign product IDs to seller
        for (auto& p : products)
            if (p->getSellerId() == 2) sellers[0]->addProductId(p->getId());
    }

    void addElectronics(const std::string& name, const std::string& desc,
                        const std::string& brand, double price, int stock,
                        int sellerId, const std::string& sellerName, int warranty) {
        auto p = std::make_unique<Electronics>(nextProductId++, name, desc,
                                               brand, price, stock, sellerId, sellerName, warranty);
        products.push_back(std::move(p));
    }

    void addClothing(const std::string& name, const std::string& desc,
                     const std::string& brand, double price, int stock,
                     int sellerId, const std::string& sellerName, const std::string& material) {
        auto p = std::make_unique<Clothing>(nextProductId++, name, desc,
                                            brand, price, stock, sellerId, sellerName, material);
        products.push_back(std::move(p));
    }

    void addBook(const std::string& name, const std::string& desc,
                 const std::string& brand, double price, int stock,
                 int sellerId, const std::string& sellerName,
                 const std::string& author, const std::string& isbn) {
        auto p = std::make_unique<Books>(nextProductId++, name, desc,
                                         brand, price, stock, sellerId, sellerName, author, isbn);
        products.push_back(std::move(p));
    }

public:
    // Singleton access
    static Platform* getInstance() {
        if (!instance) instance = new Platform();
        return instance;
    }

    std::string getPlatformName() const { return platformName; }

    // ---- USER MANAGEMENT ----
    Customer* registerCustomer(const std::string& name, const std::string& email,
                               const std::string& password, const std::string& phone) {
        for (auto& c : customers)
            if (c->getEmail() == email) throw std::runtime_error("Email already registered");
        auto c = std::make_unique<Customer>(nextUserId++, name, email, password, phone);
        Customer* ptr = c.get();
        customers.push_back(std::move(c));
        notify(ptr->getId(), "Welcome to " + platformName + "! Happy Shopping 🛍️", "system");
        return ptr;
    }

    Seller* registerSeller(const std::string& name, const std::string& email,
                           const std::string& password, const std::string& phone,
                           const std::string& storeName) {
        auto s = std::make_unique<Seller>(nextUserId++, name, email, password, phone, storeName);
        Seller* ptr = s.get();
        sellers.push_back(std::move(s));
        notify(ptr->getId(), "Your seller account is under review. We'll notify you soon.", "system");
        return ptr;
    }

    User* login(const std::string& email, const std::string& password) {
        for (auto& a : admins)
            if (a->getEmail() == email && a->authenticate(password)) return a.get();
        for (auto& s : sellers)
            if (s->getEmail() == email && s->authenticate(password)) return s.get();
        for (auto& c : customers)
            if (c->getEmail() == email && c->authenticate(password)) return c.get();
        return nullptr;
    }

    // ---- PRODUCT OPERATIONS ----
    const std::vector<std::unique_ptr<Product>>& getAllProducts() const { return products; }

    Product* getProductById(int id) {
        for (auto& p : products)
            if (p->getId() == id) return p.get();
        return nullptr;
    }

    std::vector<Product*> searchProducts(const std::string& query) {
        std::vector<Product*> results;
        std::string q = query;
        std::transform(q.begin(), q.end(), q.begin(), ::tolower);
        for (auto& p : products) {
            if (!p->getIsActive()) continue;
            std::string name = p->getName(), cat = p->getCategory(), brand = p->getBrand();
            std::transform(name.begin(),  name.end(),  name.begin(),  ::tolower);
            std::transform(cat.begin(),   cat.end(),   cat.begin(),   ::tolower);
            std::transform(brand.begin(), brand.end(), brand.begin(), ::tolower);
            if (name.find(q) != std::string::npos ||
                cat.find(q)  != std::string::npos ||
                brand.find(q)!= std::string::npos)
                results.push_back(p.get());
        }
        return results;
    }

    std::vector<Product*> getProductsByCategory(const std::string& category) {
        std::vector<Product*> results;
        for (auto& p : products)
            if (p->getIsActive() && p->getCategory() == category)
                results.push_back(p.get());
        return results;
    }

    std::vector<Product*> getProductsBySeller(int sellerId) {
        std::vector<Product*> results;
        for (auto& p : products)
            if (p->getSellerId() == sellerId)
                results.push_back(p.get());
        return results;
    }

    int addProduct(std::unique_ptr<Product> p) {
        int id = p->getId();
        products.push_back(std::move(p));
        return id;
    }

    // ---- ORDER OPERATIONS ----
    Order* placeOrder(Customer* customer, const Address& address, PaymentMethod method) {
        if (customer->getCart().isEmpty())
            throw std::runtime_error("Cart is empty");

        // Check stock
        for (auto& ci : customer->getCart().getItems()) {
            if (ci.product->getStock() < ci.quantity)
                throw std::runtime_error("Insufficient stock for: " + ci.product->getName());
        }

        // Deduct stock
        for (auto& ci : customer->getCart().getItems())
            ci.product->reduceStock(ci.quantity);

        auto order = std::make_unique<Order>(
            customer->getId(), customer->getName(),
            customer->getCart().getItems(), address, method);

        Order* ptr = order.get();
        orders.push_back(std::move(order));

        customer->addOrderId(ptr->getId());
        customer->getCart().clear();
        customer->updateMembership();
        customer->addPoints((int)(ptr->getTotalAmount() / 100));
        totalRevenue += ptr->getTotalAmount();

        notify(customer->getId(),
               "Order #" + std::to_string(ptr->getId()) + " placed successfully! ₹" +
               std::to_string((int)ptr->getTotalAmount()), "order");

        return ptr;
    }

    Order* getOrderById(int id) {
        for (auto& o : orders)
            if (o->getId() == id) return o.get();
        return nullptr;
    }

    std::vector<Order*> getOrdersByCustomer(int customerId) {
        std::vector<Order*> result;
        for (auto& o : orders)
            if (o->getCustomerId() == customerId) result.push_back(o.get());
        return result;
    }

    const std::vector<std::unique_ptr<Order>>& getAllOrders() const { return orders; }

    bool cancelOrder(int orderId, int customerId) {
        Order* o = getOrderById(orderId);
        if (!o || o->getCustomerId() != customerId || !o->canCancel()) return false;
        o->setStatus(OrderStatus::CANCELLED);
        // Restore stock
        for (auto& item : o->getItems()) {
            Product* p = getProductById(item.productId);
            if (p) p->restoreStock(item.quantity);
        }
        notify(customerId, "Order #" + std::to_string(orderId) + " cancelled. Refund initiated.", "order");
        return true;
    }

    bool updateOrderStatus(int orderId, OrderStatus newStatus) {
        Order* o = getOrderById(orderId);
        if (!o) return false;
        o->setStatus(newStatus);
        notify(o->getCustomerId(),
               "Order #" + std::to_string(orderId) + " is now " + o->statusString(), "order");
        return true;
    }

    // ---- COUPONS ----
    Coupon* getCoupon(const std::string& code) {
        for (auto& c : coupons)
            if (c.code == code && c.isActive) return &c;
        return nullptr;
    }

    // ---- NOTIFICATIONS ----
    void notify(int userId, const std::string& msg, const std::string& type) {
        time_t t = time(nullptr);
        notifications.push_back({userId, msg, type, false, std::string(ctime(&t))});
    }

    std::vector<Notification*> getNotifications(int userId) {
        std::vector<Notification*> result;
        for (auto& n : notifications)
            if (n.userId == userId && !n.isRead) result.push_back(&n);
        return result;
    }

    // ---- ADMIN REPORTS ----
    struct PlatformStats {
        int    totalUsers;
        int    totalSellers;
        int    totalProducts;
        int    totalOrders;
        double totalRevenue;
        int    pendingOrders;
        int    pendingSellerVerifications;
    };

    PlatformStats getStats() const {
        int pending = 0, pendingSellers = 0;
        for (auto& o : orders) if (o->getStatus() == OrderStatus::PENDING) ++pending;
        for (auto& s : sellers) if (!s->getIsVerified()) ++pendingSellers;
        return {
            (int)customers.size(),
            (int)sellers.size(),
            (int)products.size(),
            (int)orders.size(),
            totalRevenue,
            pending,
            pendingSellers
        };
    }

    // ---- COLLECTIONS for serialization ----
    const std::vector<std::unique_ptr<Customer>>& getCustomers() const { return customers; }
    const std::vector<std::unique_ptr<Seller>>&   getSellers()   const { return sellers; }
    const std::vector<std::unique_ptr<Admin>>&     getAdmins()    const { return admins; }
    const std::vector<Coupon>&                     getCoupons()   const { return coupons; }
    double getTotalRevenue() const { return totalRevenue; }

    void verifySeller(int sellerId, bool status) {
        for (auto& s : sellers)
            if (s->getId() == sellerId) { s->setVerified(status); return; }
    }

    void toggleProductStatus(int productId) {
        Product* p = getProductById(productId);
        if (p) p->setActive(!p->getIsActive());
    }

    void toggleUserStatus(int userId) {
        for (auto& c : customers)
            if (c->getId() == userId) { c->setActive(!c->getIsActive()); return; }
    }
};

Platform* Platform::instance = nullptr;
