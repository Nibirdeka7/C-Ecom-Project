#pragma once
#include "Product.h"
#include "User.h"
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

// ============================================================
//  CART ITEM
// ============================================================
struct CartItem {
    Product* product;
    int quantity;
    std::string selectedSize;
    std::string selectedColor;

    double getTotal() const {
        return product->getDiscountedPrice() * quantity;
    }
};

// ============================================================
//  SHOPPING CART
// ============================================================
class Cart {
    int customerId;
    std::vector<CartItem> items;

public:
    explicit Cart(int customerId) : customerId(customerId) {}

    void addItem(Product* p, int qty = 1, const std::string& size = "", const std::string& color = "") {
        for (auto& item : items) {
            if (item.product->getId() == p->getId()) {
                item.quantity += qty;
                return;
            }
        }
        items.push_back({p, qty, size, color});
    }

    bool removeItem(int productId) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->product->getId() == productId) {
                items.erase(it);
                return true;
            }
        }
        return false;
    }

    bool updateQuantity(int productId, int qty) {
        for (auto& item : items) {
            if (item.product->getId() == productId) {
                if (qty <= 0) return removeItem(productId);
                item.quantity = qty;
                return true;
            }
        }
        return false;
    }

    void clear() { items.clear(); }

    double getSubtotal() const {
        double total = 0;
        for (auto& item : items) total += item.getTotal();
        return total;
    }

    double getDeliveryCharge() const {
        return getSubtotal() >= 499 ? 0 : 40;
    }

    double getTotal() const {
        return getSubtotal() + getDeliveryCharge();
    }

    int getItemCount() const {
        int count = 0;
        for (auto& item : items) count += item.quantity;
        return count;
    }

    const std::vector<CartItem>& getItems() const { return items; }
    bool isEmpty() const { return items.empty(); }
    int getCustomerId() const { return customerId; }

    void display() const {
        std::cout << "\n=== CART (" << items.size() << " items) ===\n";
        for (auto& item : items) {
            std::cout << "  " << item.product->getName()
                      << " x" << item.quantity
                      << " = ₹" << std::fixed << std::setprecision(2) << item.getTotal() << "\n";
        }
        std::cout << "Subtotal: ₹" << getSubtotal() << "\n";
        std::cout << "Delivery: ₹" << getDeliveryCharge() << "\n";
        std::cout << "TOTAL:    ₹" << getTotal() << "\n";
    }
};

// ============================================================
//  ORDER ITEM
// ============================================================
struct OrderItem {
    int         productId;
    std::string productName;
    std::string brand;
    int         quantity;
    double      priceAtPurchase;
    double      discountAtPurchase;
    std::string size;

    double getTotal() const {
        return priceAtPurchase * (1.0 - discountAtPurchase / 100.0) * quantity;
    }
};

// ============================================================
//  PAYMENT
// ============================================================
struct Payment {
    int           orderId;
    PaymentMethod method;
    PaymentStatus status;
    double        amount;
    std::string   transactionId;
    std::string   timestamp;

    std::string methodString() const {
        switch(method) {
            case PaymentMethod::COD:        return "Cash on Delivery";
            case PaymentMethod::UPI:        return "UPI";
            case PaymentMethod::CARD:       return "Credit/Debit Card";
            case PaymentMethod::NETBANKING: return "Net Banking";
            case PaymentMethod::WALLET:     return "Wallet";
        }
        return "Unknown";
    }

    std::string statusString() const {
        switch(status) {
            case PaymentStatus::PENDING:  return "Pending";
            case PaymentStatus::SUCCESS:  return "Success";
            case PaymentStatus::FAILED:   return "Failed";
            case PaymentStatus::REFUNDED: return "Refunded";
        }
        return "Unknown";
    }
};

// ============================================================
//  ORDER
// ============================================================
class Order {
    static int nextId;
    int         id;
    int         customerId;
    std::string customerName;
    std::vector<OrderItem> items;
    Address     deliveryAddress;
    OrderStatus status;
    Payment     payment;
    double      totalAmount;
    std::string orderDate;
    std::string expectedDelivery;
    std::string trackingId;
    bool        isReviewed;

public:
    Order(int customerId, const std::string& customerName,
          const std::vector<CartItem>& cartItems,
          const Address& address, PaymentMethod payMethod)
        : id(++nextId), customerId(customerId), customerName(customerName),
          deliveryAddress(address), status(OrderStatus::PENDING), isReviewed(false)
    {
        totalAmount = 0;
        for (auto& ci : cartItems) {
            OrderItem oi;
            oi.productId           = ci.product->getId();
            oi.productName         = ci.product->getName();
            oi.brand               = ci.product->getBrand();
            oi.quantity            = ci.quantity;
            oi.priceAtPurchase     = ci.product->getPrice();
            oi.discountAtPurchase  = ci.product->getDiscount();
            oi.size                = ci.selectedSize;
            totalAmount           += oi.getTotal();
            items.push_back(oi);
        }
        // Delivery charge
        if (totalAmount < 499) totalAmount += 40;

        // Payment
        payment.orderId      = id;
        payment.method       = payMethod;
        payment.amount       = totalAmount;
        payment.status       = (payMethod == PaymentMethod::COD)
                               ? PaymentStatus::PENDING : PaymentStatus::SUCCESS;
        payment.transactionId = "TXN" + std::to_string(id) + "X" + std::to_string(time(nullptr));

        time_t t = time(nullptr);
        orderDate = std::string(ctime(&t));
        trackingId = "TRK" + std::to_string(id * 1000 + rand() % 999);
    }

    // Getters
    int         getId()           const { return id; }
    int         getCustomerId()   const { return customerId; }
    OrderStatus getStatus()       const { return status; }
    double      getTotalAmount()  const { return totalAmount; }
    std::string getOrderDate()    const { return orderDate; }
    std::string getTrackingId()   const { return trackingId; }
    const Payment& getPayment()   const { return payment; }
    const Address& getAddress()   const { return deliveryAddress; }
    const std::vector<OrderItem>& getItems() const { return items; }
    std::string getCustomerName() const { return customerName; }

    void setStatus(OrderStatus s) { status = s; }

    std::string statusString() const {
        switch(status) {
            case OrderStatus::PENDING:   return "Pending";
            case OrderStatus::CONFIRMED: return "Confirmed";
            case OrderStatus::SHIPPED:   return "Shipped";
            case OrderStatus::DELIVERED: return "Delivered";
            case OrderStatus::CANCELLED: return "Cancelled";
            case OrderStatus::RETURNED:  return "Returned";
        }
        return "Unknown";
    }

    bool canCancel() const {
        return status == OrderStatus::PENDING || status == OrderStatus::CONFIRMED;
    }

    bool canReturn() const {
        return status == OrderStatus::DELIVERED;
    }

    void display() const {
        std::cout << "\n=== ORDER #" << id << " ===\n";
        std::cout << "Date:    " << orderDate;
        std::cout << "Status:  " << statusString() << "\n";
        std::cout << "Items:\n";
        for (auto& item : items) {
            std::cout << "  - " << item.productName << " x" << item.quantity
                      << " = ₹" << std::fixed << std::setprecision(2) << item.getTotal() << "\n";
        }
        std::cout << "Total:   ₹" << totalAmount << "\n";
        std::cout << "Payment: " << payment.methodString() << " [" << payment.statusString() << "]\n";
        std::cout << "Tracking:" << trackingId << "\n";
        std::cout << "Deliver: " << deliveryAddress.toString() << "\n";
    }
};

int Order::nextId = 1000;
