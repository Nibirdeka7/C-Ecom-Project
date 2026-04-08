#pragma once
#include "User.h"
#include "Order.h"
#include "Product.h"
#include <vector>
#include <map>
#include <algorithm>

// ============================================================
//  WISHLIST
// ============================================================
class Wishlist {
    int customerId;
    std::vector<int> productIds;
public:
    explicit Wishlist(int cid) : customerId(cid) {}
    void add(int pid)    { productIds.push_back(pid); }
    void remove(int pid) {
        auto it = std::find(productIds.begin(), productIds.end(), pid);
        if (it != productIds.end()) productIds.erase(it);
    }
    bool contains(int pid) const {
        return std::find(productIds.begin(), productIds.end(), pid) != productIds.end();
    }
    const std::vector<int>& getIds() const { return productIds; }
};

// ============================================================
//  CUSTOMER
// ============================================================
class Customer : public User {
    std::vector<Address>    addresses;
    std::vector<int>        orderIds;
    Cart                    cart;
    Wishlist                wishlist;
    double                  walletBalance;
    int                     rewardPoints;
    std::string             membershipTier; // Bronze, Silver, Gold, Platinum

public:
    Customer(int id, const std::string& name, const std::string& email,
             const std::string& password, const std::string& phone)
        : User(id, name, email, password, phone, UserRole::CUSTOMER),
          cart(id), wishlist(id), walletBalance(0), rewardPoints(0),
          membershipTier("Bronze") {}

    std::string getRoleString() const override { return "Customer"; }

    void showDashboard() const override {
        std::cout << "\n===== CUSTOMER DASHBOARD =====\n";
        std::cout << "Welcome, " << name << "! [" << membershipTier << " Member]\n";
        std::cout << "Wallet: ₹" << walletBalance << " | Points: " << rewardPoints << "\n";
        std::cout << "Total Orders: " << orderIds.size() << "\n";
        std::cout << "Cart Items: " << cart.getItemCount() << "\n";
        std::cout << "Wishlist: " << wishlist.getIds().size() << " items\n";
    }

    // Cart operations
    Cart& getCart() { return cart; }
    const Cart& getCart() const { return cart; }

    // Wishlist
    Wishlist& getWishlist() { return wishlist; }

    // Addresses
    void addAddress(const Address& a) { addresses.push_back(a); }
    const std::vector<Address>& getAddresses() const { return addresses; }
    Address* getDefaultAddress() {
        return addresses.empty() ? nullptr : &addresses[0];
    }

    // Orders
    void addOrderId(int oid) { orderIds.push_back(oid); }
    const std::vector<int>& getOrderIds() const { return orderIds; }

    // Wallet & Points
    double getWalletBalance() const { return walletBalance; }
    void   addWallet(double amt)    { walletBalance += amt; }
    bool   useWallet(double amt) {
        if (walletBalance < amt) return false;
        walletBalance -= amt;
        return true;
    }
    int  getRewardPoints() const { return rewardPoints; }
    void addPoints(int pts) { rewardPoints += pts; }

    void updateMembership() {
        if (orderIds.size() >= 50)      membershipTier = "Platinum";
        else if (orderIds.size() >= 20) membershipTier = "Gold";
        else if (orderIds.size() >= 5)  membershipTier = "Silver";
        else                            membershipTier = "Bronze";
    }
    std::string getMembershipTier() const { return membershipTier; }
};

// ============================================================
//  SELLER
// ============================================================
class Seller : public User {
    std::string storeName;
    std::string storeDescription;
    Address     storeAddress;
    std::vector<int> productIds;
    std::vector<int> orderIds;
    double      totalRevenue;
    double      rating;
    int         totalRatings;
    bool        isVerified;
    double      commissionRate;  // % taken by platform
    std::string bankAccount;
    std::string gstNumber;

public:
    Seller(int id, const std::string& name, const std::string& email,
           const std::string& password, const std::string& phone,
           const std::string& storeName)
        : User(id, name, email, password, phone, UserRole::SELLER),
          storeName(storeName), totalRevenue(0), rating(0),
          totalRatings(0), isVerified(false), commissionRate(10.0) {}

    std::string getRoleString() const override { return "Seller"; }

    void showDashboard() const override {
        std::cout << "\n===== SELLER DASHBOARD =====\n";
        std::cout << "Store: " << storeName << (isVerified ? " ✓" : " (Pending Verification)") << "\n";
        std::cout << "Total Products: " << productIds.size() << "\n";
        std::cout << "Total Orders:   " << orderIds.size() << "\n";
        std::cout << "Revenue: ₹" << totalRevenue << "\n";
        std::cout << "Rating:  " << rating << " (" << totalRatings << " reviews)\n";
    }

    // Products
    void addProductId(int pid) { productIds.push_back(pid); }
    const std::vector<int>& getProductIds() const { return productIds; }

    // Orders
    void addOrderId(int oid) { orderIds.push_back(oid); }
    const std::vector<int>& getOrderIds() const { return orderIds; }

    // Revenue
    void addRevenue(double amt) { totalRevenue += amt * (1.0 - commissionRate / 100.0); }
    double getTotalRevenue() const { return totalRevenue; }

    // Getters
    std::string getStoreName()    const { return storeName; }
    bool        getIsVerified()   const { return isVerified; }
    double      getCommission()   const { return commissionRate; }
    std::string getGST()          const { return gstNumber; }
    double      getRating()       const { return rating; }

    // Setters
    void setVerified(bool v)                  { isVerified = v; }
    void setCommissionRate(double r)          { commissionRate = r; }
    void setGST(const std::string& g)         { gstNumber = g; }
    void setBankAccount(const std::string& b) { bankAccount = b; }
    void setStoreName(const std::string& s)   { storeName = s; }

    void addRating(double r) {
        rating = (rating * totalRatings + r) / (totalRatings + 1);
        ++totalRatings;
    }
};

// ============================================================
//  ADMIN
// ============================================================
class Admin : public User {
    std::vector<std::string> actionLog;
    int         adminLevel; // 1=Support, 2=Manager, 3=SuperAdmin
    std::string department;

public:
    Admin(int id, const std::string& name, const std::string& email,
          const std::string& password, const std::string& phone, int level = 3)
        : User(id, name, email, password, phone, UserRole::ADMIN),
          adminLevel(level), department("Operations") {}

    std::string getRoleString() const override { return "Admin"; }

    void showDashboard() const override {
        std::cout << "\n===== ADMIN DASHBOARD =====\n";
        std::cout << "Admin: " << name << " (Level " << adminLevel << ")\n";
        std::cout << "Recent Actions: " << actionLog.size() << "\n";
    }

    void logAction(const std::string& action) {
        time_t t = time(nullptr);
        std::string ts = std::string(ctime(&t));
        ts.pop_back(); // remove newline
        actionLog.push_back("[" + ts + "] " + action);
    }

    void showLogs() const {
        std::cout << "\n=== ACTION LOG ===\n";
        int start = std::max(0, (int)actionLog.size() - 20);
        for (int i = start; i < (int)actionLog.size(); ++i)
            std::cout << actionLog[i] << "\n";
    }

    int getAdminLevel() const { return adminLevel; }
    const std::vector<std::string>& getLogs() const { return actionLog; }
};
