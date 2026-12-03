#include <iostream>
#include <iomanip>
#include <string>
#include "VendingMachine.h"
#include "Admin.h"
#include "AllergenChecker.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "ApplePayPayment.h"
#include "Maintenance.h"
#include <cassert>
#include <stdexcept>
#include "Date.h"

using namespace std;

// Keeps asking until the user types a number
double readNumber() {
    double value;
    while (!(cin >> value)) {
        cin.clear();             // clear the error
        cin.ignore(1000, '\n');  // skip what they typed
        cout << "please enter a valid number: ";
    }
    return value;
}

//interactive demo: the user picks a product and a payment method by typing numbers
void runDemo() {
    cout << fixed << setprecision(2);   // show prices as e.g. 1.50

    //set up the machine and stock it
    VendingMachine machine;
    Admin admin(1, machine.getInventory());
    admin.addProduct(Product(1, "Oat Bar", 1.50, Date(1, 12, 2026), {"nuts"}, {"vegetarian"}, 5));
    admin.addProduct(Product(2, "Gummies", 1.20, Date(1, 3, 2027), {}, {"vegetarian"}, 8));
    admin.addProduct(Product(3, "Drink", 1.00, Date(1, 6, 2027), {}, {"vegan"}, 10));

    //ask about allergies once at the start
    string allergy;
    cout << "Enter an allergy (or 'none'): ";
    cin >> allergy;
    AllergenChecker checker({allergy});

    int transactionID = 1000;

    while (true) {
        //show the menu
        cout << "\n--- Menu --" << endl;
        vector<Product> products = machine.getInventory().getProducts();
        for (size_t i = 0; i < products.size(); i++) {
            cout << products[i].getProductID() << ") " << products[i].getName()
                 << " - $" << products[i].getPrice()
                 << " (" << products[i].getStockQuantity() << " left)" << endl;
        }
        cout << "0) Quit" << endl << "Choose a product please: ";

        int choice = readNumber();
        if (choice == 0) break;

        if (!machine.selectProduct(choice)) {
            cout << "Not available! You must try again." << endl;
            continue;
        }
        Product selected = machine.getSelectedProduct().value();

        //alergy warning: let the user cancel
        if (checker.hasMatchingAllergens(selected)) {
            cout << checker.generateWarning(selected) << ". continue? (1 =yes, 0 = no): ";
            int confirm = readNumber();
            if (confirm != 1) {
                machine.cancelTransaction();
                continue;
            }
        }

        //choose a payment method
        cout << "pay with: 1) card  2) cash  3) apple Pay: ";
        int method = readNumber();
        transactionID++;
        bool paid = false;

        if (method == 1) {
            string lastFour;
            cout << "Eenter last 4 card digits: ";
            cin >> lastFour;
            CardPayment card(selected.getPrice(), lastFour, transactionID);
            paid = machine.makePayment(card);
        } else if (method == 2) {
            cout << "insert cash ($): ";
            double inserted = readNumber();
            CashPayment cash(selected.getPrice(), inserted, transactionID);
            paid = machine.makePayment(cash);
            if (paid) cout << "Change: $" << cash.calculateChange() << endl;
        } else if (method == 3) {
            ApplePayPayment applePay(selected.getPrice(), "demo-token", transactionID);
            paid = machine.makePayment(applePay);
        }

        //dispense the product if paid, otherwise cancel
        if (paid) {
            machine.dispenseProduct();
            cout << "payment successful. enjoy your " << selected.getName() << "!" << endl;
        } else {
            cout << "payment failed, transaction cancelled." << endl;
            machine.cancelTransaction();
        }
    }
    cout << "Goodbyeee!" << endl;
}

int main() {
    runDemo();
    // Unit tests go here (test engineer)
    ////////////////////////////////////Date Testing///////////////////////////////////////
//creates a valid date for testing
Date date(15, 6, 2026);

    //assertion, checks that the constructor stores the correct values
    assert(date.getDay() == 15);
    assert(date.getMonth() == 6);
    assert(date.getYear() == 2026);

    std::cout << "Constructor and getter test passed. \n";

    //checks that singke digit days and months have leading zeros
Date formattedDate(5, 3, 2026);
    assert(formattedDate.toString() == "05/03/2026");

    //checks formatting when the day and month have two digits
    Date decemberDate(15, 12, 2026);
    assert(decemberDate.toString() == "15/12/2026");

std:: cout << "Date formatting test passed.\n";

//checks earlier dates across different years, months and days
    assert(Date(31, 12, 2025).isBefore(Date(1, 1, 2026)));
    assert(Date(30, 4, 2026).isBefore(Date(1, 5, 2026)));
    assert(Date(14, 6, 2026).isBefore(Date(15, 6, 2026)));

    //checks that equal dates are not considered earlier
    assert(!Date(15, 6, 2026).isBefore(Date(15, 6, 2026)));

//checks that later dates are not considered earlier
    assert(!Date(1, 1, 2027).isBefore(Date(31, 12, 2026)));
    assert(!Date(1, 5, 2026).isBefore(Date(30, 4, 2026)));
    assert(!Date(15, 6, 2026).isBefore(Date(14, 6, 2026)));

std::cout << "Date comparison test passed.\n";

    return 0;

    ///////////////////////////////////Date Testing///////////////////////////////////////

    //////////////////////////////// MAINTENANCE TESTING ////////////////////////////////
    // inas maintenance test
    Inventory inventory;

    Product product1(101, "Oat Bar", 1.50, Date(31, 12, 2099),
                     {"nuts"}, {"vegetarian"}, 5);

    inventory.addProduct(product1);

    Maintenance maintenance(1, inventory);

    // Test 1: Check maintenance ID
    assert(maintenance.getMaintenanceID() == 1);

    // Test 2: Restock product
    maintenance.restockProduct(101, 10);
    assert(inventory.checkStock(101) == 15);

    // Test 3: Restock another product
    Product product2(102, "Gummies", 1.20, Date(31, 12, 2099),
                     {}, {"vegetarian"}, 8);

    inventory.addProduct(product2);

    maintenance.restockProduct(101, 5);
    assert(inventory.checkStock(101) == 20);
    assert(inventory.checkStock(102) == 8);

    // Test 4: Zero quantity should throw an exception
    bool zeroCaught = false;

    try {
        maintenance.restockProduct(101, 0);
    }
    catch (const invalid_argument&) {
        zeroCaught = true;
    }

    assert(zeroCaught);

    // Test 5: Negative quantity should throw an exception
    bool negativeCaught = false;

    try {
        maintenance.restockProduct(101, -5);
    }
    catch (const invalid_argument&) {
        negativeCaught = true;
    }

    assert(negativeCaught);

    // Test 6: All products have stock
    assert(maintenance.checkMachineStatus() == true);

    // Test 7: One product is out of stock
    inventory.updateStock(102, 0);
    assert(maintenance.checkMachineStatus() == false);

    return 0;

    //////////////////////////////// END MAINTENANCE TESTING ////////////////////////////////

}