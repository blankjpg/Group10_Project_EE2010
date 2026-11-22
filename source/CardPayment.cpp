//
// Created by anton on 14/11/2026.
//

#include "CardPayment.h"

//Constructor: sets up the payment details and last four card digits
CardPayment::CardPayment(double amount, const std::string& cardLastFour, int transactionID)
    :Payment(amount, "card", transactionID), cardLastFour(cardLastFour) {
}
//card payment processing is being implemented
bool CardPayment::processPayment() {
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

    return false;
}