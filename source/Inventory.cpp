//
// Created by anton on 14/11/2026.
//

#include "Inventory.h"
#include <stdexcept>

using namespace std;

//helper,  returns the position of the product in the list, or -1 if not found
int Inventory::findIndex(int productID) const {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].getProductID() == productID) return i;
    }
    return -1;
}

void Inventory::addProduct(const Product& product) {
    products.push_back(product);
}

void Inventory::removeProduct(int productID) {
    int i = findIndex(productID);
    if (i != -1) products.erase(products.begin() + i);
}

vector<Product> Inventory::getProducts() const {
    return products;
}

//expired products have their stock set to 0
void Inventory::checkExpiry(Date today) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].isExpired(today)) products[i].setStockQuantity(0);
    }
}

bool Inventory::checkAvailability(int productID) const {
    return checkStock(productID) > 0;
}

void Inventory::markUnavailable(int productID) {
    updateStock(productID, 0);
}

//returns the stock, or 0 if product is not found
int Inventory::checkStock(int productID) const {
    int i = findIndex(productID);
    return (i == -1) ? 0 : products[i].getStockQuantity();
}

void Inventory::updateStock(int productID, int quantity) {
    int i = findIndex(productID);
    if (i == -1) throw invalid_argument("Product not found");
    products[i].setStockQuantity(quantity);
}

//goes backwards so erasing an item doesn't skip the next one, basically stops skipping in lists
void Inventory::removeExpiredProducts(Date today) {
    for (int i = products.size() - 1; i >= 0; i--) {
        if (products[i].isExpired(today)) products.erase(products.begin() + i);
    }
}