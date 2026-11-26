//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_PRODUCT_H
#define GROUP10_PROJECT_EE2010_PRODUCT_H
#include <string>
#include <vector>
#include "Date.h"

//class diagram has 7 attributes to product, all had to include in the public consctructor decleration
class Product {
public:
    Product(int productID, std::string name, double price, Date expiryDate,
            std::vector<std::string> allergens,
            std::vector<std::string> dietaryTags, int stockQuantity);

};


#endif //GROUP10_PROJECT_EE2010_PRODUCT_H