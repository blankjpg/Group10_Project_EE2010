//
// Created by anton on 14/11/2026.
//

#include "Product.h"
#include <stdexcept>
#include "Product.h"
using namespace std;

//constructor
//all these parameters based off class diagram and product.h
Product::Product(int productID, string name, double price, Date expiryDate,
                 vector<string> allergens, vector<string> dietaryTags,
                 int stockQuantity)
    : productID{productID}, name{name}, price{price}, expiryDate{expiryDate},
      allergens{allergens}, dietaryTags{dietaryTags},
      stockQuantity{stockQuantity} {
    if (price <= 0) {
        throw invalid_argument("price has to be a positive number");
        //stock can be 0 (sold out) but never negative
    }
    if (stockQuantity < 0) {
        throw invalid_argument("stock cant be negative!");
    }

}

//all getters, basicallt giving deifnitions of the getters declared in product,h
int Product::getProductID() const { return productID; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
Date Product::getExpiryDate() const { return expiryDate; }
vector<string> Product::getAllergens() const { return allergens; }
vector<string> Product::getDietaryTags() const { return dietaryTags; }
int Product::getStockQuantity() const { return stockQuantity; }


//SETTERS!!
void Product::setPrice(double newPrice) {
    if (newPrice <= 0) {
        throw invalid_argument("Price must be greater than 0");
    }
    price = newPrice;//updates the price everytime cant be 0
}

void Product::setStockQuantity(int newStock) {
    if (newStock < 0) {
        throw invalid_argument("Stock cannot be negative");
    }
    stockQuantity = newStock;//updates the stock level, but its not allowed to be negative, can be sold out (0)
}

bool Product::isExpired(Date today) const {
    return expiryDate.isBefore(today);//returns true if the expirey date is before today
}



bool Product::isValidPrice() const { return price > 0; }
bool Product::isValidStock() const { return stockQuantity >= 0; }
