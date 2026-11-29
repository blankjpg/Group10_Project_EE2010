//
// Created by anton on 14/11/2026.
//

#include "VendingMachine.h"

using namespace std;

Inventory& VendingMachine::getInventory() { return inventory; }
optional<Product> VendingMachine::getSelectedProduct() const { return selectedProduct; }

// stores the product with this ID as the selection, if it is in stock only
bool VendingMachine::selectProduct(int productID) {
    vector<Product> products = inventory.getProducts();
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].getProductID() == productID && products[i].getStockQuantity() > 0) {
            selectedProduct = products[i];
            return true;
        }
    }
    return false;
}

// lecture 7 describes dynamic binding, which is used here. the correct processPayment() runs for card, cash or Apple Pay
bool VendingMachine::makePayment(Payment& payment) {
    if (!selectedProduct.has_value()) return false;
    paymentSuccessful = payment.processPayment();
    return paymentSuccessful;
}

bool VendingMachine::canDispense() const {
    return selectedProduct.has_value() && paymentSuccessful;
}

//only dispenses if paid for; reduces stock by 1,  and then clears the transaction
void VendingMachine::dispenseProduct() {
    if (!canDispense()) return;
    int id = selectedProduct.value().getProductID();
    inventory.updateStock(id, inventory.checkStock(id) - 1);
    resetTransaction();
}

void VendingMachine::cancelTransaction() { resetTransaction(); }

void VendingMachine::resetTransaction() {
    selectedProduct.reset();
    paymentSuccessful = false;
}