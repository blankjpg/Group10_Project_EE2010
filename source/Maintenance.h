//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_MAINTENANCE_H
#define GROUP10_PROJECT_EE2010_MAINTENANCE_H

#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include "Inventory.h"

//a maintenance worker who restocks products and checks the machine
class Maintenance {
public:
    //takes the machine's Inventory by reference so it changes the real stock
    Maintenance(int maintenanceID, Inventory& inventory);

    int getMaintenanceID() const;

    void restockProduct(int productID, int quantity);  //adds stock to a product
    bool checkMachineStatus() const;                    //true if every product is in stock

private:
    int maintenanceID;
    Inventory& inventory;   //reference to the machine's inventory (not a copy)
};

#endif // MAINTENANCE_H


#endif //GROUP10_PROJECT_EE2010_MAINTENANCE_H