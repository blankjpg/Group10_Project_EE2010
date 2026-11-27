//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_INVENTORY_H
#define GROUP10_PROJECT_EE2010_INVENTORY_H
#include <vector>
#include "Product.h"
#include "Date.h"

//this class basically stores and manages all of the item si the vending machine
class Inventory {
public:
    //Admin and vendingMachine classes both use this, its to add and remove products
    void addProduct(const Product& product);
    void removeProduct(int productID);
    std::vector<Product> getProducts() const; //i had to use the vector because the size of the array can change,(more items can be added in real life)

    void checkExpiry(Date today);                       //marks expired products unavailable
    bool checkAvailability(int productID) const;        // rue if the product has stock
    void markUnavailable(int productID);                //sets the product's stock to 0
    int checkStock(int productID) const;                //returns the stock (0 if not found)
    void updateStock(int productID, int quantity);      //sets a new stock level
    void removeExpiredProducts(Date today);             //deletes all expired products

private:
    std::vector<Product> products;

    int findIndex(int productID) const;   //helper:position of a product
};


#endif //GROUP10_PROJECT_EE2010_INVENTORY_H