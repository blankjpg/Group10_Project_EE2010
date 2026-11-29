//
// Created by anton on 14/11/2026.
//

#include "Maintenance.h"
#include <stdexcept>

using namespace std;

//member intialisier use in lecture 4 basically a reference member must be set here
Maintenance::Maintenance(int maintenanceID, Inventory& inventory)
    : maintenanceID{maintenanceID}, inventory{inventory} {}

int Maintenance::getMaintenanceID() const { return maintenanceID; }

//add the quantity to the current stock (reuses Inventory's functions)
void Maintenance::restockProduct(int productID, int quantity) {
    if (quantity <= 0) {
        throw invalid_argument("Restock quantity cant be 0! you cant not restock anything!");
    }
    inventory.updateStock(productID, inventory.checkStock(productID) + quantity);
}

//returns false if any product is out of stock (needs restocking)
bool Maintenance::checkMachineStatus() const {
    vector<Product> products = inventory.getProducts();
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].getStockQuantity() == 0) return false;
    }
    return true;
}