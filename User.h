#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <ctime>

// ============================================================
//  ENUM TYPES
// ============================================================
enum class UserRole { ADMIN, SELLER, CUSTOMER };
enum class OrderStatus { PENDING, CONFIRMED, SHIPPED, DELIVERED, CANCELLED, RETURNED };
enum class PaymentMethod { COD, UPI, CARD, NETBANKING, WALLET };
enum class PaymentStatus { PENDING, SUCCESS, FAILED, REFUNDED };

// ============================================================
//  ADDRESS
// ============================================================
struct Address {
    std::string street, city, state, pincode, country;
    std::string toString() const {
        return street + ", " + city + ", " + state + " - " + pincode + ", " + country;
    }
};

// ============================================================
//  BASE USER CLASS  (Abstract)
// ============================================================
class User {
protected:
    int         id;
    std::string name;
    std::string email;
    std::string password;   // hashed in real scenario
    std::string phone;
    UserRole    role;
    bool        isActive;
    std::string createdAt;

public:
    User(int id, const std::string& name, const std::string& email,
         const std::string& password, const std::string& phone, UserRole role)
        : id(id), name(name), email(email), password(password),
          phone(phone), role(role), isActive(true)
    {
        time_t t = time(nullptr);
        createdAt = std::string(ctime(&t));
    }

    virtual ~User() = default;

    // Pure virtual – every role must implement its dashboard
    virtual void showDashboard() const = 0;
    virtual std::string getRoleString() const = 0;

    // Getters
    int         getId()       const { return id; }
    std::string getName()     const { return name; }
    std::string getEmail()    const { return email; }
    std::string getPhone()    const { return phone; }
    UserRole    getRole()     const { return role; }
    bool        getIsActive() const { return isActive; }
    std::string getPassword() const { return password; }

    // Setters
    void setName(const std::string& n)  { name  = n; }
    void setPhone(const std::string& p) { phone = p; }
    void setActive(bool a)              { isActive = a; }
    void setPassword(const std::string& p) { password = p; }

    bool authenticate(const std::string& pwd) const { return password == pwd; }

    virtual void display() const {
        std::cout << "[" << getRoleString() << "] " << name
                  << " | " << email << " | Active: " << isActive << "\n";
    }
};
