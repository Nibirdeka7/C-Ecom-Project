#pragma once
#include <string>
#include <vector>
#include <iostream>

// ============================================================
//  REVIEW
// ============================================================
struct Review {
    int         customerId;
    std::string customerName;
    int         rating;       // 1-5
    std::string comment;
    std::string date;

    void display() const {
        std::cout << "  ★" << rating << " by " << customerName
                  << ": " << comment << "\n";
    }
};

// ============================================================
//  PRODUCT  (can be extended by Subclasses like Electronics, Clothing)
// ============================================================
class Product {
protected:
    int         id;
    std::string name;
    std::string description;
    std::string category;
    std::string brand;
    double      price;
    double      discountPercent;
    int         stock;
    int         sellerId;
    std::string sellerName;
    std::string imageUrl;
    bool        isActive;
    std::vector<Review> reviews;
    std::vector<std::string> images;
    std::vector<std::string> tags;

public:
    Product() : id(0), price(0), discountPercent(0), stock(0), sellerId(0), isActive(true) {}

    Product(int id, const std::string& name, const std::string& desc,
            const std::string& category, const std::string& brand,
            double price, int stock, int sellerId, const std::string& sellerName)
        : id(id), name(name), description(desc), category(category), brand(brand),
          price(price), discountPercent(0), stock(stock),
          sellerId(sellerId), sellerName(sellerName), isActive(true) {}

    virtual ~Product() = default;

    // Getters
    int         getId()          const { return id; }
    std::string getName()        const { return name; }
    std::string getDescription() const { return description; }
    std::string getCategory()    const { return category; }
    std::string getBrand()       const { return brand; }
    double      getPrice()       const { return price; }
    double      getDiscount()    const { return discountPercent; }
    int         getStock()       const { return stock; }
    int         getSellerId()    const { return sellerId; }
    std::string getSellerName()  const { return sellerName; }
    std::string getImageUrl()    const { return imageUrl; }
    bool        getIsActive()    const { return isActive; }
    const std::vector<Review>& getReviews() const { return reviews; }

    double getDiscountedPrice() const {
        return price * (1.0 - discountPercent / 100.0);
    }

    double getAverageRating() const {
        if (reviews.empty()) return 0;
        double sum = 0;
        for (auto& r : reviews) sum += r.rating;
        return sum / reviews.size();
    }

    // Setters
    void setPrice(double p)         { price = p; }
    void setDiscount(double d)      { discountPercent = d; }
    void setStock(int s)            { stock = s; }
    void setActive(bool a)          { isActive = a; }
    void setImageUrl(const std::string& url) { imageUrl = url; }
    void setName(const std::string& n)       { name = n; }
    void setDescription(const std::string& d){ description = d; }
    void addTag(const std::string& t)        { tags.push_back(t); }

    bool reduceStock(int qty) {
        if (stock < qty) return false;
        stock -= qty;
        return true;
    }
    void restoreStock(int qty) { stock += qty; }

    void addReview(const Review& r) { reviews.push_back(r); }

    virtual void display() const {
        std::cout << "[" << id << "] " << name << " (" << brand << ")"
                  << " | ₹" << getDiscountedPrice();
        if (discountPercent > 0) std::cout << " (" << discountPercent << "% off)";
        std::cout << " | Stock: " << stock
                  << " | Rating: " << getAverageRating() << "\n";
    }

    virtual std::string getType() const { return "General"; }
};

// ============================================================
//  DERIVED PRODUCT TYPES  (Polymorphism)
// ============================================================
class Electronics : public Product {
    int warrantyMonths;
    std::string specifications;
public:
    Electronics(int id, const std::string& name, const std::string& desc,
                const std::string& brand, double price, int stock,
                int sellerId, const std::string& sellerName, int warranty)
        : Product(id, name, desc, "Electronics", brand, price, stock, sellerId, sellerName),
          warrantyMonths(warranty) {}

    std::string getType() const override { return "Electronics"; }
    int getWarranty() const { return warrantyMonths; }
    void setSpecifications(const std::string& s) { specifications = s; }

    void display() const override {
        Product::display();
        std::cout << "   Warranty: " << warrantyMonths << " months\n";
    }
};

class Clothing : public Product {
    std::vector<std::string> sizes;
    std::vector<std::string> colors;
    std::string material;
public:
    Clothing(int id, const std::string& name, const std::string& desc,
             const std::string& brand, double price, int stock,
             int sellerId, const std::string& sellerName, const std::string& material)
        : Product(id, name, desc, "Clothing", brand, price, stock, sellerId, sellerName),
          material(material) {}

    std::string getType() const override { return "Clothing"; }
    void addSize(const std::string& s) { sizes.push_back(s); }
    void addColor(const std::string& c) { colors.push_back(c); }
    const std::vector<std::string>& getSizes() const { return sizes; }

    void display() const override {
        Product::display();
        std::cout << "   Material: " << material << "\n";
    }
};

class Books : public Product {
    std::string author;
    std::string isbn;
    std::string publisher;
    int pages;
public:
    Books(int id, const std::string& name, const std::string& desc,
          const std::string& brand, double price, int stock,
          int sellerId, const std::string& sellerName,
          const std::string& author, const std::string& isbn)
        : Product(id, name, desc, "Books", brand, price, stock, sellerId, sellerName),
          author(author), isbn(isbn), pages(0) {}

    std::string getType() const override { return "Books"; }
    std::string getAuthor() const { return author; }
};
