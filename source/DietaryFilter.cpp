//
// Created by anton on 14/11/2026.
//

#include "DietaryFilter.h"

using namespace std;

DietaryFilter::DietaryFilter(const vector<string>& requirements)
    : requirements{requirements} {}

//loop which goes through every item and compares it with what the user selected, add it to a suitable list if it matches.
vector<Product> DietaryFilter::filterProducts(const vector<Product>& products) const {
    vector<Product> suitable; //this si the list it gets added to. its a vector because it can constantly change size depending on the dietry requirement
    for (size_t i = 0; i <products.size(); i++) {
        if (checkSuitability(products[i])) suitable.push_back(products[i]);
    }
    return suitable;
    //its a local variable so the list doesnt get saved, will constantly get redone, when the function ends, suitable gets deleted, and a fresh suitable is made for the next request.
}

