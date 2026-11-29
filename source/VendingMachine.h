//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_VENDINGMACHINE_H
#define GROUP10_PROJECT_EE2010_VENDINGMACHINE_H

#ifndef VENDINGMACHINE_H
#define VENDINGMACHINE_H

#include <optional>
#include "Inventory.h"
#include "Payment.h"

//The vending machine section. lets you select a product, pay, then dispenses it.
class VendingMachine {
public:
    Inventory& getInventory();                       // ets Admin/Maintenance use the real stock
    std::optional<Product> getSelectedProduct() const;

    bool selectProduct(int productID);   //return true if the product is in stock
    bool makePayment(Payment& payment);  //any payment type (polymorphism mark :)  )
    bool canDispense() const;            //true if item is selected and paid for
    void dispenseProduct();              //takes 1 from stock, then resets
    void cancelTransaction();
    void resetTransaction();

private:
    std::optional<Product> selectedProduct;   //empty until a product is selected
    Inventory inventory;
    bool paymentSuccessful{false};
};

#endif // VENDINGMACHINE_H



#endif //GROUP10_PROJECT_EE2010_VENDINGMACHINE_H