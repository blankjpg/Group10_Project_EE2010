//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_ALLERGENCHECKER_H
#define GROUP10_PROJECT_EE2010_ALLERGENCHECKER_H

#ifndef ALLERGENCHECKER_H
#define ALLERGENCHECKER_H

#include <string>
#include <vector>
#include "Product.h"

//checks products against the user's allergies
class AllergenChecker {
public:
    AllergenChecker(const std::vector<std::string>& userAllergies);

    //returns true if the product contains any of the user's allergens
    bool hasMatchingAllergens(const Product& product) const;

    //returns a warning listing the matching allergens, or "no allergies" if there are none
    std::string generateWarning(const Product& product) const;

private:
    std::vector<std::string> userAllergies;
};

#endif // ALLERGENCHECKER_H
#endif //GROUP10_PROJECT_EE2010_ALLERGENCHECKER_H