//
// Created by anton on 14/11/2026.
//

#include "CardPayment.h"

//Constructor: sets up the payment details and last four card digits
CardPayment::CardPayment(double amount, const std::string& cardLastFour, int transactionID)
    :Payment(amount, "card", transactionID), cardLastFour(cardLastFour) {
}
//processes a simulated card payment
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
  //the stored card details must contain exactly four characters
    if (cardLastFour.length() != 4) {
        return false;
    }
  //checks that every character is a digit from 0 to 9
    for (char digit : cardLastFour) {
        if (digit < '0' || digit > '9') {
            return false;
        }
    }
    //simulate approval after the checks; no bank is contacted
    setStatus("successful");
    return true;

}