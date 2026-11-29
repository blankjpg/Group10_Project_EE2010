//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_ADMIN_H
#define GROUP10_PROJECT_EE2010_ADMIN_H
#ifndef ADMIN_H
#define ADMIN_H

#include "Inventory.h"

//The idea is that theres an 'admin' in the machine which manages the products
class Admin {
public:
    //takes the machines inventory by reference, so it changes the real list
    Admin(int adminID, Inventory& inventory);

    int getAdminID() const;

    void addProduct(const Product& product);     //adds a new product
    void removeProduct(int productID);           //removes a product by ID
    void updateProduct(const Product& product);  //replaces the product with the same ID

private:
    int adminID;
    Inventory& inventory;   //reference to the machine's inventory (not a copy)
};

#endif // ADMIN_H




#endif //GROUP10_PROJECT_EE2010_ADMIN_H