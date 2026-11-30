#include <iostream>
#include <iomanip>
#include <string>
#include "VendingMachine.h"
#include "Admin.h"
#include "AllergenChecker.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "ApplePayPayment.h"
using namespace std;

//DEMO to show clive
void runDemo() {
    cout << fixed << setprecision(2);   // show prices as e.g. 1.50

    //set up the machine and stock it
    VendingMachine machine;
    Admin admin(1, machine.getInventory());
    admin.addProduct(Product(1, "Oat Bar", 1.50, Date(1, 12, 2026), {"nuts"}, {"vegetarian"}, 5));
    admin.addProduct(Product(2, "Gummies", 1.20, Date(1, 3, 2027), {}, {"vegetarian"}, 8));
    admin.addProduct(Product(3, "Drink", 1.00, Date(1, 6, 2027), {}, {"vegan"}, 10));

    // Ask about allergies once at the start
    string allergy;
    cout << "Enter an allergy (or 'none'): ";
    cin >> allergy;
    AllergenChecker checker({allergy});

    int transactionID = 1000;

    while (true) {
        // Show the menu
        cout << "\n--- Menu ---" << endl;
        vector<Product> products = machine.getInventory().getProducts();
        for (size_t i = 0; i < products.size(); i++) {
            cout << products[i].getProductID() << ") " << products[i].getName()
                 << " - £" << products[i].getPrice()
                 << " (" << products[i].getStockQuantity() << " left)" << endl;
        }
        cout << "0) Quit" << endl << "Choose a product: ";

        int choice;
        cin >> choice;
        if (choice == 0) break;

        if (!machine.selectProduct(choice)) {
            cout << "Not available, try again." << endl;
            continue;
        }
        Product selected = machine.getSelectedProduct().value();

        // Allergy warning: let the user cancel
        if (checker.hasMatchingAllergens(selected)) {
            cout << checker.generateWarning(selected) << ". Continue? (1 = yes, 0 = no): ";
            int confirm;
            cin >> confirm;
            if (confirm != 1) {
                machine.cancelTransaction();
                continue;
            }
        }

        // Choose a payment method
        cout << "Pay with: 1) Card  2) Cash  3) Apple Pay: ";
        int method;
        cin >> method;
        transactionID++;
        bool paid = false;

        if (method == 1) {
            string lastFour;
            cout << "Enter last 4 card digits: ";
            cin >> lastFour;
            CardPayment card(selected.getPrice(), lastFour, transactionID);
            paid = machine.makePayment(card);
        } else if (method == 2) {
            double inserted;
            cout << "Insert cash (£): ";
            cin >> inserted;
            CashPayment cash(selected.getPrice(), inserted, transactionID);
            paid = machine.makePayment(cash);
            if (paid) cout << "Change: £" << cash.calculateChange() << endl;
        } else if (method == 3) {
            ApplePayPayment applePay(selected.getPrice(), "demo-token", transactionID);
            paid = machine.makePayment(applePay);
        }

        // Dispense if paid, otherwise cancel
        if (paid) {
            machine.dispenseProduct();
            cout << "Payment successful. Enjoy your " << selected.getName() << "!" << endl;
        } else {
            cout << "Payment failed, transaction cancelled." << endl;
            machine.cancelTransaction();
        }
    }
    cout << "Goodbye!" << endl;
}

int main() {
    // Unit tests go here (test engineer)
    std::cout<< "helloe timone";
    // TIP Press <shortcut actionId="RenameElement"/> when your caret is at the <b>lang</b> variable name to see how CLion can help you rename it.
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";
    my name is inas

    for (int i = 1; i <= 5; i++) {
        // TIP Press <shortcut actionId="Debug"/> to start debugging your code. We have set one <icon src="AllIcons.Debugger.Db_set_breakpoint"/> breakpoint for you, but you can always add more by pressing <shortcut actionId="ToggleLineBreakpoint"/>.
        std::cout << "i = " << i << std::endl;
    }

    testApplePayPayment();
    std::cout << "Apple Pay test passed.\n";

    testCardPayment();
    std::cout << "Card Payment test passed.\n";

    testCashPayment();
    std::cout << "Cash Payment test passed.\n";

    return 0;

}
    runDemo();   // comment this out when submitting with the unit tests
    return 0;
}