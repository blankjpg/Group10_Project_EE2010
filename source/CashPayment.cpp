//
// Created by anton on 14/11/2026.
//

#include <cmath>// it provides std::isfinite and std::round
#include "CashPayment.h"

//constructor: sets up the payment details and cash inserted
CashPayment::CashPayment(double amount, double amountInserted, int transactionID)

:Payment(amount, "cash", transactionID),//calls the parent constructor
amountInserted(amountInserted) { //stores the cash  inserted
}
//checks whether the cash payment can succeed
bool CashPayment::processPayment() {
    //A cancelled payment cannot be processed
if (isCancelled()) {
    return false;
}
//avoids processing an already successful payment again
if (isSuccessful()) {
    return true;
}
 //checks that the amount due is valid
if (!isValidAmount()) {
    return false;
}
//reject invalid or negative cash amount
if (!std::isfinite(amountInserted)|| amountInserted <0.0) {
    return false;
}
//compare rounded pence to avoid small decimal rounding differences
    const double amountDuePence = std::round(getAmount() * 100.0);
    const double insertedPence = std::round(amountInserted * 100.0);
//rejects overflow or an amount that is due rounds to zero
if (!std::isfinite(amountDuePence)|| !std::isfinite(insertedPence) || amountDuePence <=0.0) {
    return false;
}
   //leave the payment pending if there is not enough cash
if (insertedPence < amountDuePence) {
    return false;
}
    //enough cash has been inserted so marks the payment successful
    setStatus("successful");
    return true;

}
//returns the change due in pounds after a successful payment
double CashPayment::calculateChange() const {
//no change is due before the payment succeeds
    if (!isSuccessful()) {
        return 0.0;
    }
//calculate using rounded pence then convert back to pounds
    const double insertedPence = std::round(amountInserted * 100.0);
    const double amountDuePence = std::round(getAmount() * 100.0);
    return(insertedPence - amountDuePence) / 100.0;
}