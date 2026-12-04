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
#include "DietaryFilter.h"
#include <vector>
#include "Product.h"
#include "Inventory.h"
//small note i had to use the dollar symbol because the pound symbol on my keybord doesnt work properly.
using namespace std;

//add a welcome screen
//add a section where i ask for dietry re, like vegan and veg, same format w

/* COMMENTING OUT THE DEMO STARTS HERE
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
// Prints the welcome screen at the start of the demo
void showWelcome() {
    cout << "==========================================" << endl;
    cout << "        WELCOME TO THE SNACK MACHINE       " << endl;
    cout << "==========================================" << endl;
    cout << "  1. tell us about any allergies" << endl;
    cout<<"2.tell us about any dietry requirements"<< endl;
    cout << "  3. pick a product by its number" << endl;
    cout << "  3.pay by card, cash or Apple Pay" << endl;
    cout << "  type 0 at the menu to quit" << endl;
    cout << "==========================================" << endl << endl;
}

//interactive demo: the user picks a product and a payment method by typing numbers
void runDemo() {
    cout << fixed << setprecision(2);   // show prices as e.g. 1.50
    showWelcome();

    //set up the machine and stock it
    VendingMachine machine;
    Admin admin(1, machine.getInventory());
    admin.addProduct(Product(1, "Oat Bar", 1.50, Date(1, 12, 2026), {"nuts"}, {"vegetarian"}, 5));
    admin.addProduct(Product(2, "Gummies", 1.20, Date(1, 3, 2027), {}, {"vegetarian"}, 8));
    admin.addProduct(Product(3, "Drink", 1.00, Date(1, 6, 2027), {}, {"vegan"}, 10));

    //ask about allergies once at the start
    string allergy;
    cout << "enter an allergy (or 'none'): ";
    cin >> allergy;
    AllergenChecker checker({allergy});

    // Ask about dietary requirements once at the start
    string diet;
    cout << "Enter a dietary requirement, e.g. vegan or vegetarian (or 'none'): ";
    cin >> diet;
    vector<string> requirements;
    if (diet != "none") requirements.push_back(diet);
    DietaryFilter filter(requirements);

    int transactionID = 1000;

    while (true) {
        //show the menu
        cout << "\n--- Menu --" << endl;
        vector<Product> products = machine.getInventory().getProducts();
        for (size_t i = 0; i < products.size(); i++) {
            cout << products[i].getProductID() << ") " << products[i].getName()
                 << " - $" << products[i].getPrice()
                 << " (" << products[i].getStockQuantity() << "  are left)" << endl;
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
        // Dietary warning: let the user cancel
        if (!filter.checkSuitability(selected)) {
            cout << "warning: " << selected.getName() << " is not " << diet
                 << ".  would you like to continue? (1 = yes, 0 = no): ";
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
COMMENTING OUT THE DEMO ENDS HERE */

////////////////////////////////////date testing/////////////////////////////////////////////
//checks that an invalid date throws the expected exception
void checkInvalidDate(int day, int month, int year) {
    bool exceptionThrown = false;

    //tries to create a date that should be rejected
    try {
        Date invalidDate(day, month, year);
    }
    //exception handling: catches the expected invalid date error
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
//assertion: checks that the expected exception was thrown
    assert(exceptionThrown);
}

int main() {
    //runDemo();
    // Unit tests go here (test engineer)
    //////////////////////Inventory testing///////////////////////////////
//creates a seperate inventory for these tests
Inventory testInventory;

    //checks the new inventory starts emplty
    assert(testInventory.getProducts(). empty());
    //creates twoo test products
    Product inventorySnack(
        301, "Test snack", 1.50, Date(31, 12, 2099),
        {}, {"vegetarian"}, 10
        );
    Product inventoryDrink(302, "Test drink", 2.00, Date(31, 12, 2099),
        {},{}, 5);

    //adds both products to the invetory
    testInventory.addProduct(inventorySnack);
    testInventory.addProduct(inventoryDrink);

    //checks that both products and their details were stored
    std::vector<Product> storedProducts = testInventory.getProducts();

    assert(storedProducts.size() == 2);
    assert(storedProducts.at(0).getProductID() == 301);
    assert(storedProducts.at(0).getName() == "Test snack");
    assert(storedProducts.at(0).getStockQuantity() == 10);
    assert(storedProducts.at(1).getProductID() == 302);
    assert(storedProducts.at(1).getStockQuantity() == 5);

//removes the first product and checks the correct one remains
    testInventory.removeProduct(301);

storedProducts = testInventory.getProducts();
    assert(storedProducts.size() == 1);
    assert(storedProducts.at(0).getProductID()== 302);

    //removing an unknown ID should leavee the inventorty unchanged
    testInventory.removeProduct(999);

    storedProducts = testInventory.getProducts();
    assert(storedProducts.size() == 1);
    assert(storedProducts.at(0).getProductID() == 302);

    //removes the last product and checks the inventory is empty
    testInventory.removeProduct(302);
    assert(testInventory.getProducts(). empty());

    std::cout <<"inventory adding removing tests passed\n";

    //creates a seperate inventory for stocks test
    Inventory stockInventory;
    stockInventory.addProduct(inventorySnack);
    stockInventory.addProduct(inventoryDrink);

    //checks starting stock and availability
    assert(stockInventory.checkStock(301) == 10);
    assert(stockInventory.checkAvailability(301));
    //an unknown product should have zero stock and be unavaiable
 assert(stockInventory.checkStock(999) == 0);
//
    assert(!stockInventory.checkAvailability(999));
    ///checks that updateStock replaces the sstock level
    stockInventory.updateStock(301, 20);
    assert(stockInventory.checkStock(301) == 20);

    //updating one product should not change anopther
assert(stockInventory.checkStock(302)== 5);
    // /zero stockk should make the product unavailable
    stockInventory.updateStock(301, 0);
    assert(stockInventory.checkStock(301) == 0);
    assert(!stockInventory.checkAvailability(301));

    //restorring stock should make the product available again
    stockInventory.updateStock(301, 8);
    assert(stockInventory.checkStock(301) == 8);
    assert(stockInventory.checkAvailability(301));
    //exception handling: checks that negative stock is rejected
    bool negativeStockThrown = false;
// t
    try {
        stockInventory.updateStock(301, -1);
    }
    catch (const std::invalid_argument&) {
        negativeStockThrown = true;
    }

    //assertionss, checks the exception and unchanged stock
    assert(negativeStockThrown);
    assert(stockInventory.checkStock(301) == 8);

    //checks that markUnavailable sets stock to zero
    stockInventory.markUnavailable(301);
    assert(stockInventory.checkStock(301) == 0);
    assert(!stockInventory.checkAvailability(301));
    //updating an unknown product should throww an exception
    bool missingUpdateThrown = false;
    try {
        stockInventory.updateStock(999, 5);
    }
    catch (const std::invalid_argument&) {
        missingUpdateThrown = true;
    }
 assert(missingUpdateThrown);
    //marking an unknown product unavailable should also throw
    bool missingUnavailableThrown = false;

    try {
        stockInventory.markUnavailable(999);
    }
    catch (const std::invalid_argument&) {
        missingUnavailableThrown = true;
    }

    assert(missingUnavailableThrown);

    //faileed operations should not add products or change other stock
    assert(stockInventory.getProducts().size() == 2);
 assert(stockInventory.checkStock(302) == 5);

    std::cout << "Inventory stock and availability tests passed.\n";
    //Usses a fixed date so the test results do not change overtimex
  Date inventoryToday(15, 6, 2026);
    Inventory expiryInventory;//

    //creattes two expired products next to each other
    Product expiredSnack(
        401, "Expired snack", 1.50, Date(14, 6, 2026),
{}, {}, 10
    );

    Product expiredDrink(
        402, "Expired drink", 1.00, Date(13, 6, 2026),
        {}, {}, 5
    );

    //a pproduct expiring today isnot expired under the current rules
    Product expiresToday(
        403, "Expires today", 1.20, Date(15, 6, 2026),
{}, {}, 6
    );

    //creates a product with a future expiry date
    Product freshSnack(
        404, "Fresh snack", 2.00, Date(16, 6, 2026),
{}, {}, 8
    );
    expiryInventory.addProduct(expiredSnack);
    expiryInventory.addProduct(expiredDrink);
    expiryInventory.addProduct(expiresToday);
    expiryInventory.addProduct(freshSnack);

    //checks that expired products have zero stock and are unavailable
 expiryInventory.checkExpiry(inventoryToday);

    assert(expiryInventory.checkStock(401) == 0);
    assert(!expiryInventory.checkAvailability(401));
    assert(expiryInventory.checkStock(402) == 0);
    assert(!expiryInventory.checkAvailability(402));

    //todayzs and future expiry dates should keep their stock
    assert(expiryInventory.checkStock(403) == 6);
    assert(expiryInventory.checkAvailability(403));
    assert(expiryInventory.checkStock(404) == 8);
    assert(expiryInventory.checkAvailability(404));

    //checkExpirry should leave all products in the list
    assert(expiryInventory.getProducts().size() == 4);

    //tessts removal separately without calling checkExpiry first
    Inventory removalInventory;
    removalInventory.addProduct(expiredSnack);
    removalInventory.addProduct(expiredDrink);
    removalInventory.addProduct(expiresToday);
    removalInventory.addProduct(freshSnack);

    removalInventory.removeExpiredProducts(inventoryToday);

    //checks that both expired products were removeddd
  std::vector<Product> remainingProducts =
 removalInventory.getProducts();

    assert(remainingProducts.size() == 2);
    assert(remainingProducts.at(0).getProductID() == 403);
    assert(remainingProducts.at(1).getProductID() == 404);

    //repeeating removal should leave the valid products unchanged
 removalInventory.removeExpiredProducts(inventoryToday);

    remainingProducts = removalInventory.getProducts();
    assert(remainingProducts.size() == 2);
    assert(remainingProducts.at(0).getProductID() == 403);
    assert(remainingProducts.at(1).getProductID() == 404);

    //checks that all products are removed when alll are expired
    Inventory allExpiredInventory;
    allExpiredInventory.addProduct(expiredSnack);
    allExpiredInventory.addProduct(expiredDrink);

    allExpiredInventory.removeExpiredProducts(inventoryToday);
    assert(allExpiredInventory.getProducts().empty());

    //checks that expieryy operatiions work on an empty y inventory
    Inventory emptyExpiryInventory;
    emptyExpiryInventory.checkExpiry(inventoryToday);
    emptyExpiryInventory.removeExpiredProducts(inventoryToday);
    assert(emptyExpiryInventory.getProducts().empty());

    std::cout << "Inventory expiry tests passed.\n";
    


    //
    //////////////////////////////////Inventory testing end//////////////////////
    //////////////////////////////Dietary Filter testing///////////////////////////////
//createss products with different dietry tage for testing
    Product veganSnack(
201, "vegan snack", 1.50, Date(31, 12, 2099),
{}, {"vegan", "vegetarian"}, 10
);

    Product vegetarianSnack(
202, "Vegetarian snack", 1.20, Date(31, 12, 2099),
{}, {"vegetarian"}, 10
    );

    Product untaggedSnack(
203, "Untagged snack", 1.00, Date(31, 12, 2099),
{}, {}, 10
    );

    //sets a single dietary requirement
    DietaryFilter veganFilter({"vegan"});

    //assertion, acceptz matching tagsa and rejects missing tags
    assert(veganFilter.checkSuitability(veganSnack));
    assert(!veganFilter.checkSuitability(vegetarianSnack));
    assert(!veganFilter.checkSuitability(untaggedSnack));

std::cout<<"Single dietary requirement test passed. \n";

    //requires both vegetarian and vegan tags
    DietaryFilter multipleFilter({"vegetarian" , "vegan"});

    //accepts a product containing both required tags
    assert(multipleFilter.checkSuitability(veganSnack));

    //rejects a product mathcing only one requirement
    assert(!multipleFilter.checkSuitability(vegetarianSnack));

    //rejects a product with no dietary tags
    assert(!multipleFilter.checkSuitability(untaggedSnack));

    //no requirements should accept every product
    DietaryFilter noRequirements({});

    assert(noRequirements.checkSuitability(veganSnack));
    assert(noRequirements.checkSuitability(vegetarianSnack));
    assert(noRequirements.checkSuitability(untaggedSnack));

    std::cout<< "multiple and no requirement tests passed. \n";

//create a list containing the three test products
std::vector<Product> dietaryProducts = {
    veganSnack, vegetarianSnack, untaggedSnack
};
    //checks that only the vegan product is returned
    std::vector<Product> veganResults = veganFilter.filterProducts(dietaryProducts);

    assert(veganResults.size() == 1);
    assert(veganResults.at(0).getProductID() == 201);

    //check that more than one matching product can be returned
    DietaryFilter vegetarianFilter({"vegetarian"});

    std::vector<Product> vegetarianResults = vegetarianFilter.filterProducts(dietaryProducts);

    assert(vegetarianResults.size() == 2);
    assert(vegetarianResults.at(0).getProductID() == 201);
    assert(vegetarianResults.at(1).getProductID() == 202);

//checks that the returned product meets every requirement
std::vector<Product> multipleResults = multipleFilter.filterProducts(dietaryProducts);

    assert(multipleResults.size() == 1);
    assert(multipleResults.at(0).getProductID() == 201);

    //checks that no requirements returns every product
    std::vector<Product> allResults = noRequirements.filterProducts(dietaryProducts);

    assert(allResults.size() == 3);
    assert(allResults.at(0).getProductID() == 201);
    assert(allResults.at(1).getProductID() == 202);
    assert(allResults.at(2).getProductID() == 203);

    //checks that no matching products ggives an empty list
    DietaryFilter halalFilter({"halal"});
    assert(halalFilter.filterProducts(dietaryProducts).empty());

    //checks that an empty input list gives an emplty result
    std::vector<Product> emptyProducts;
    assert(halalFilter.filterProducts(emptyProducts).empty());

    std::cout<<"product list filtering tests passed.\n";


    /////////////////////////////////End of Dietary Filter testing/////////////////////////////
    //////////////////// Product Testing //////////////////// Inas

{
    Product product(101, "Oat Bar", 1.50,
                    Date(15, 12, 2026),
                    {"nuts"}, {"vegetarian"}, 5);

    // Test 1: Product ID
    assert(product.getProductID() == 101);

    // Test 2: Product name
    assert(product.getName() == "Oat Bar");

    // Test 3: Product price
    assert(product.getPrice() == 1.50);

    // Test 4: Expiry date
    assert(!product.getExpiryDate().isBefore(Date(15, 12, 2026)));
    assert(!Date(15, 12, 2026).isBefore(product.getExpiryDate()));

    // Test 5: Allergens
    assert(product.getAllergens() == vector<string>{"nuts"});

    // Test 6: Dietary tags
    assert(product.getDietaryTags() == vector<string>{"vegetarian"});

    // Test 7: Stock quantity
    assert(product.getStockQuantity() == 5);

    // Test 8: Update price
    product.setPrice(2.50);
    assert(product.getPrice() == 2.50);

    // Test 9: Update stock quantity
    product.setStockQuantity(10);
    assert(product.getStockQuantity() == 10);

    // Test 10: Expiry status
    assert(product.isExpired(Date(16, 12, 2026)) == true);
    assert(product.isExpired(Date(14, 12, 2026)) == false);
    assert(product.isExpired(Date(15, 12, 2026)) == false);

    // Test 11: Valid price
    assert(product.isValidPrice() == true);

    // Test 12: Valid stock
    assert(product.isValidStock() == true);

    // Test 13: Zero stock
    product.setStockQuantity(0);
    assert(product.getStockQuantity() == 0);
    assert(product.isValidStock() == true);

    // Test 14: Invalid price
    bool invalidPriceCaught = false;
    try {
        product.setPrice(0);
    }
    catch (const invalid_argument&) {
        invalidPriceCaught = true;
    }
    assert(invalidPriceCaught);
    assert(product.getPrice() == 2.50);

    // Test 15: Invalid stock
    bool invalidStockCaught = false;
    try {
        product.setStockQuantity(-5);
    }
    catch (const invalid_argument&) {
        invalidStockCaught = true;
    }
    assert(invalidStockCaught);
    assert(product.getStockQuantity() == 0);

    // Test 16: Constructor with invalid price
    bool constructorPriceCaught = false;
    try {
        Product invalidProduct(102, "Drink", -1.00,
                               Date(15, 12, 2026), {}, {}, 5);
    }
    catch (const invalid_argument&) {
        constructorPriceCaught = true;
    }
    assert(constructorPriceCaught);

    // Test 17: Constructor with negative stock
    bool constructorStockCaught = false;
    try {
        Product invalidProduct(103, "Drink", 1.00,
  Date(15, 12, 2026), {}, {}, -5);
    }
    catch (const invalid_argument&) {
        constructorStockCaught = true;
    }
    assert(constructorStockCaught);

    cout << "All Product tests passed!" << endl;
}

////////////////// End Product Testing //////////////////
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

//checks a valid leap day
    Date leapDay(29, 2, 2024);
    assert(leapDay.getDay() == 29);

    //a century divisible by 400 is a leap year
    Date centuryLeapDay(29, 2, 2000);
    assert(centuryLeapDay.getDay() == 29);

    //checks valid dates at the end of a month
    Date aprilEnd(30, 4, 2026);
    assert(aprilEnd.getDay() == 30);

    Date februaryEnd(28, 2, 2025);
    assert(februaryEnd.getDay() == 28);

    //checks invalid days and months lenghts
    checkInvalidDate(0, 1, 2026);
    checkInvalidDate(-1, 1, 2026);
    checkInvalidDate(32, 1, 2026);
    checkInvalidDate(31, 4, 2026);
    checkInvalidDate(30, 2, 2024);

//checks that non leap years reject 29 february
    checkInvalidDate(29, 2, 2025);
    checkInvalidDate(29, 2, 1900);

//checks invalid months and years
    checkInvalidDate(1, 0, 2026);
    checkInvalidDate(1, 13, 2026);
    checkInvalidDate(1, 1, 0);
    checkInvalidDate(1, 1, -1);

std::cout <<"leap year and invalid date tests passed. \n";

    /////////////////////////////////// End Date Testing///////////////////////////////////////
    ///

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

    cout << "maintenance tests have passed" << endl;


    //////////////////////////////// END MAINTENANCE TESTING ////////////////////////////////
    //////////////////////////////// ADMIN TESTING ////////////////////////////////
    ///anotniya testing///
    {
        Inventory adminInventory;
        Admin admin(1, adminInventory);

        //test 1: checks the admin ID
        assert(admin.getAdminID() == 1);

        //test 2: add products
        admin.addProduct(Product(201, "Oat Bar", 1.50, Date(31, 12, 2099),
                                 {"nuts"}, {"vegetarian"}, 5));
        admin.addProduct(Product(202, "Drink", 1.00, Date(31, 12, 2099),
                                 {}, {"vegan"}, 10));
        assert(adminInventory.getProducts().size() == 2);
        assert(adminInventory.checkStock(201) == 5);

        //test 3: updates a product (same ID replaces the old one)
        admin.updateProduct(Product(201, "Oat Bar", 2.00, Date(31, 12, 2099),
                                    {"nuts"}, {"vegetarian"}, 7));
        assert(adminInventory.getProducts().size() == 2);
        assert(adminInventory.checkStock(201) == 7);

        //test 4: testing to remove a product
        admin.removeProduct(202);
        assert(adminInventory.getProducts().size() == 1);
        assert(adminInventory.checkStock(202) == 0);
        assert(adminInventory.checkStock(201) == 7);

        //test 5: removing an ID that doesn't exist changes nothing in the test, checking to see if it works
        admin.removeProduct(999);
        assert(adminInventory.getProducts().size() == 1);

        cout << "admin tests have passed" << endl;
    }
    //////////////////////////////// END ADMIN TESTING ////////////////////////////////
    //////////////////////////////// ALLERGEN CHECKER TESTING ////////////////////////////////
    ///antoniyas test allergen//
    {
        Product nutBar(301, "Nut Bar", 1.50, Date(31, 12, 2099), {"nuts", "milk"}, {"vegetarian"}, 5);
        Product fruitPot(302, "Fruit Pot", 2.00, Date(31, 12, 2099), {}, {"vegan"}, 5);

        AllergenChecker checker({"nuts", "eggs"});

        //test 1:pproduct containing one of the user's allergens is detected
        assert(checker.hasMatchingAllergens(nutBar) ==true);

        //test 2: product with no allergens is safe
        assert(checker.hasMatchingAllergens(fruitPot) ==false);

        //test 3:wrning lists only the matching allergen (milk is not one of the user's)
        //cout << "[" << checker.generateWarning(nutBar) << "]" << endl;
        //the line above was for testing because i got an error with compiling
        //realised it was a capital letter error, orignially said it failed aasrtion but ended up working when i changed
        //the caps of warning
        assert(checker.generateWarning(nutBar) == "warning: contains nuts");

        //test 4: is suppose to give no warning for for a safe product
        assert(checker.generateWarning(fruitPot) == "");

        //test 5: several matches are all listed
        AllergenChecker multiChecker({"nuts", "milk"});
        assert(multiChecker.generateWarning(nutBar) == "warning: contains nuts milk");

        //test 6: User with no allergies gets no warnings testing to see if the correct output is given
        AllergenChecker noAllergies({});
        assert(noAllergies.hasMatchingAllergens(nutBar) == false);

        //test 7: Matching is case-sensitive, for examples nuts has to have a capital N
        AllergenChecker capitalChecker({"Nuts"});
        assert(capitalChecker.hasMatchingAllergens(nutBar) == false);

        cout << "allergenChecker tests passed" << endl;
    }
    //////////////////////////////// END ALLERGEN CHECKER TESTING ////////////////////////////////
    /////
    ///
    ///    //////////////////////////////// CASH PAYMENT TESTING ////////////////////////////////
    {
        // exact cash succeeds with no change
        CashPayment exact(1.50, 1.50, 601);
        assert(exact.processPayment() == true);
        assert(exact.calculateChange() == 0.0);

        // too much cash succeeds and gives the right change
        CashPayment over(1.20, 2.00, 602);
        assert(over.processPayment() == true);
        assert(over.calculateChange() == 0.8);

        // not enough cash fails and gives no change
        CashPayment under(1.50, 1.00, 603);
        assert(under.processPayment() == false);
        assert(under.isSuccessful() == false);
        assert(under.calculateChange() == 0.0);

        // negative cash fails
        CashPayment negative(1.50, -2.00, 604);
        assert(negative.processPayment() == false);

        //invalid amount due (zero) fails
        CashPayment zeroDue(0.0, 2.00, 605);
        assert(zeroDue.processPayment() == false);

        cout << "cash payment tests passed" << endl;
    }
    //////////////////////////////// END CASH PAYMENT TESTING ////////////////////////////////

    //////////////////////////////// CARD PAYMENT TESTING ////////////////////////////////
    {
        //valid 4-digit card succeeds
        CardPayment valid(2.00, "1234", 701);
        assert(valid.processPayment() == true);
        assert(valid.isSuccessful() == true);

        // too little amount of digits fails for example, 12 11, istead of 1234
        CardPayment tooShort(2.00, "123", 702);
        assert(tooShort.processPayment() == false);

        // too many digits fails
        CardPayment tooLong(2.00, "12345", 703);
        assert(tooLong.processPayment() == false);

        // letters in the card number fail
        CardPayment letters(2.00, "12a4", 704);
        assert(letters.processPayment() == false);

        // invalid amount due (zero) fails
        CardPayment zeroDue(0.0, "1234", 705);
        assert(zeroDue.processPayment() == false);

        cout << "CardPayment tests passed" << endl;
    }
    //////////////////////////////// END CARD PAYMENT TESTING ////////////////////////////////

    //////////////////////////////// APPLE PAY PAYMENT TESTING ////////////////////////////////
    {
        //valid token succeeds
        ApplePayPayment valid(2.00, "token123", 801);
        assert(valid.processPayment() == true);
        assert(valid.isSuccessful() == true);

        //empty token fails
        ApplePayPayment noToken(2.00, "", 802);
        assert(noToken.processPayment() == false);

        // invalid amount due (zero) fails
        ApplePayPayment zeroDue(0.0, "token123", 803);
        assert(zeroDue.processPayment() == false);

        //cancelled payment cannot be processed
        ApplePayPayment cancelled(2.00, "token123", 804);
        cancelled.cancelPayment();
        assert(cancelled.processPayment() == false);

        cout << "ApplePayPayment tests passed" << endl;
    }
    //////////////////////////////// END APPLE PAY PAYMENT TESTING ////////////////////////////////

    //////////////////////////////// POLYMORPHISM TESTING ////////////////////////////////
    {
        // a Payment referall/reference  runs the correct child's processPayment()
        CashPayment cash(1.00, 0.50, 901);       // not enough cash
        CardPayment card(1.00, "1234", 902);     // valid card
        Payment& first = cash;
        Payment& second = card;
        assert(first.processPayment() == false);   //cash Payments version
        assert(second.processPayment() == true);   //card Payments version

        cout << "polymorphism tests passed" << endl;
    }
    //////////////////////////////// END POLYMORPHISM TESTING ////////////////////////////////
    ///    //////////////////////////////// PAYMENT CLASS TESTING ////////////////////////////////
    // payment is abstract so we cant make one directly, testing it through a card payment instead
    //its ind of repetative with car testing but wanted to add it just to make sure//
    {
        //checking getamount gives back what we put in
        CardPayment payment(1.50, "1234", 501);
        assert(payment.getAmount() == 1.50);

        //a normal positive amount should be fine
        assert(payment.isValidAmount() == true);

        //zero or negative shouldnt count as valid
        CardPayment zero(0.0, "1234", 502);
        CardPayment negative(-1.0, "1234", 503);
        assert(zero.isValidAmount() == false);
        assert(negative.isValidAmount() == false);

        //brand new payment, shouldnt be successful yet
        assert(payment.isSuccessful() == false);

        //process it and it should go through
        assert(payment.processPayment() == true);
        assert(payment.isSuccessful() == true);

        //if you cancel first it shouldnt let you pay
        CardPayment cancelled(1.50, "1234", 504);
        cancelled.cancelPayment();
        assert(cancelled.processPayment() == false);
        assert(cancelled.isSuccessful() == false);

        //cancelling after its already paid doesnt undo it
        payment.cancelPayment();
        assert(payment.isSuccessful() == true);

        //paying again when its already done still says true
        assert(payment.processPayment() == true);

        //cant pay if the amount is invalid
        assert(zero.processPayment() == false);

        cout << "all payment class tests have passed" << endl;
    }
    //////////////////////////////// END PAYMENT CLASS TESTING ////////////////////////////////
//////////////////// Vending Machine Testing //////////////////// Inas

{
    VendingMachine machine;

    Product product(101, "Oat Bar", 1.50,
                    Date(15, 12, 2026),
                    {"nuts"}, {"vegetarian"}, 5);

    Product product2(102, "Drink", 1.00,
                     Date(15, 12, 2026), {}, {}, 0);

    // Test 1: Check inventory
    machine.getInventory().addProduct(product);
    machine.getInventory().addProduct(product2);
    assert(machine.getInventory().checkStock(101) == 5);

    // Test 2: No product selected initially
    assert(machine.getSelectedProduct().has_value() == false);
    assert(machine.canDispense() == false);

    // Test 3: Select an invalid product
    assert(machine.selectProduct(999) == false);

    // Test 4: Select an out of stock product
    assert(machine.selectProduct(102) == false);

    // Test 5: Payment without selecting a product
    CashPayment payment(1.50, 2.00, 1001);
    assert(machine.makePayment(payment) == false);

    // Test 6: Select an available product
    assert(machine.selectProduct(101) == true);
    assert(machine.getSelectedProduct().has_value() == true);
    assert(machine.getSelectedProduct().value().getProductID() == 101);

    // Test 7: Cannot dispense before payment.
    assert(machine.canDispense() == false);
    machine.dispenseProduct();
    assert(machine.getInventory().checkStock(101) == 5);

    // Test 8:Insufficient payment
    CashPayment failedPayment(1.50, 1.00, 1002);
    assert(machine.makePayment(failedPayment) == false);
    assert(machine.canDispense() == false);

    // Test 9: Successful payment
    CashPayment successfulPayment(1.50, 2.00, 1003);
    assert(machine.makePayment(successfulPayment) == true);
    assert(machine.canDispense() == true);

    // Test 10: Dispense product
    machine.dispenseProduct();
    assert(machine.getInventory().checkStock(101) == 4);
    assert(machine.getSelectedProduct().has_value() == false);
    assert(machine.canDispense() == false);

    // Test 11:Cancel transaction
    machine.selectProduct(101);
    machine.cancelTransaction();
    assert(machine.getSelectedProduct().has_value() == false);
    assert(machine.canDispense() == false);
    assert(machine.getInventory().checkStock(101) == 4);

    // Test 12: Reset transaction
    machine.selectProduct(101);
    CashPayment resetPayment(1.50, 2.00, 1004);
    machine.makePayment(resetPayment);
    machine.resetTransaction();

    assert(machine.getSelectedProduct().has_value() == false);
    assert(machine.canDispense() == false);
    assert(machine.getInventory().checkStock(101) == 4);

    cout << "All Vending Machine tests passed" << endl;
}

////////////////// End Vending Machine Testing //////////////////
}