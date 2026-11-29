//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_DIETARYFILTER_H
#define GROUP10_PROJECT_EE2010_DIETARYFILTER_H

#ifndef DIETARYFILTER_H
#define DIETARYFILTER_H

#include <string>
#include <vector>
#include "Product.h"

//filters products by the user's dietary requirements (for exampl, halal, vegan, vegetarian)
class DietaryFilter {
public:
    DietaryFilter(const std::vector<std::string>& requirements);

    //returns only the products that meet every requirement which is listen( if the user writes vegan only vegan will come up)
    std::vector<Product> filterProducts(const std::vector<Product>& products) const;

    //   true if the product's dietary tags include every requirement (same principal as the line of code above)
    bool checkSuitability(const Product& product) const;

private:
    std::vector<std::string> requirements;
};

#endif // DIETARYFILTER_H


#endif //GROUP10_PROJECT_EE2010_DIETARYFILTER_H