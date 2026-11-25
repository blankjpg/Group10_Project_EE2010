//
// Created by anton on 14/11/2026.
//

#include "ApplePayPayment.h"

//T constructor: sets up the payment details and simulation token
ApplePayPayment::ApplePayPayment(double amount, const std::string& paymentToken, int transactionID)
    : Payment(amount, "Apple Pay", transactionID), paymentToken(paymentToken) {

}
//processes a simulated apple pay payment
bool ApplePayPayment::processPayment() {

    //a cancelled payment cannot be processed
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
    //rejects a missing simulation token
    if (paymentToken.empty()) {
        return false;
    }
//marks the simulated payment as successful
    setStatus("successful");
    return true;
}