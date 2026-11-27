//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_PRODUCT_H
#define GROUP10_PROJECT_EE2010_PRODUCT_H
#include <string>
#include <vector>
#include "Date.h"

//class diagram has 7 attributes to product, all had to include in the public consctructor decleration
class Product {
public:
    Product(int productID, std::string name, double price, Date expiryDate,
            std::vector<std::string> allergens,
            std::vector<std::string> dietaryTags, int stockQuantity);
    //Getters
    int getProductID() const;
    std::string getName() const;
    double getPrice() const;
    Date getExpiryDate() const;
    std::vector<std::string> getAllergens() const;
    std::vector<std::string> getDietaryTags() const;
    int getStockQuantity() const;

    //setters
    void setPrice(double newPrice);
    void setStockQuantity(int newStock);

    bool isExpired(Date today) const;      //shows true if expiry date is before today
    void applyDiscount(double percent);    //for xample  20 = 20% off
    bool isValidPrice() const;             //woul be true if price > 0
    bool isValidStock() const;             //would betrue if stock >= 0

private:
    int productID;
    std::string name;
    double price;
    Date expiryDate;
    std::vector<std::string> allergens;
    std::vector<std::string> dietaryTags;
    int stockQuantity;

};


#endif //GROUP10_PROJECT_EE2010_PRODUCT_H