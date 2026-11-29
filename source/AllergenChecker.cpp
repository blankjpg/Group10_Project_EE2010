//
// Created by anton on 14/11/2026.
//

#include "AllergenChecker.h"

using namespace std;

AllergenChecker::AllergenChecker(const vector<string>& userAllergies)
    : userAllergies{userAllergies} {}

// a match is any product allergen that is also in the user's list
bool AllergenChecker::hasMatchingAllergens(const Product& product) const {
    return generateWarning(product) != "";
}

//builds a Warning such as  contains nuts milk ( for example) from every match which aligns with  the users allergie
string AllergenChecker::generateWarning(const Product& product) const {
    vector<string> allergens = product.getAllergens();
    string matches = "";
    //nested loop because the requirements need ot be tstedt against every label on the product
    for (size_t a = 0; a < allergens.size(); a++) { //first loop going through the customers dietry nees
        for (size_t u = 0; u<userAllergies.size(); u++) { //goes through all the products lables
            if (allergens[a] ==userAllergies[u]) matches +=" " + allergens[a];
        }
    }
    if (matches == "") return ""; //if not allergies matches return nothing
    return "warning: contains" + matches;
}