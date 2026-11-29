//
// Created by anton on 14/11/2026.
//
#include "Admin.h"

// Member initialiser list, referenced from lecture 4, saying that a reference member must be set here
Admin::Admin(int adminID, Inventory& inventory)
    : adminID{adminID}, inventory{inventory} {}

int Admin::getAdminID() const { return adminID; }

void Admin::addProduct(const Product& product) {
    inventory.addProduct(product);
}

void Admin::removeProduct(int productID) {
    inventory.removeProduct(productID);
}

//removes the old version and adds the new one with the same ID
void Admin::updateProduct(const Product& product) {
    inventory.removeProduct(product.getProductID());
    inventory.addProduct(product);
}
#include "Admin.h"