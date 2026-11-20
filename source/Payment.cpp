//
// Created by anton on 14/11/2026.
//
#include "Payment.h"
#include <cmath> //provides std::isfinite

//Constructor: sets up the payment details when a child object is created
Payment::Payment(double amount, const std::string& paymentMethod,
int transactionID)

      :amount(amount), //stores the amount in pounds
status("pending"),// the payment has not been processed yet
paymentMethod(paymentMethod),//stores the chosen payment method
transactionID(transactionID) {//stores the supplied transaction ID
}
//This allows child classes to update the private payment status
void Payment::setStatus(const std::string& newStatus) {
      status = newStatus;
}
//returns true if the payment has been cancelled
bool Payment::isCancelled() const {
      return status == "cancelled";

}
//returns true if the payment has completed successfully
bool Payment::isSuccessful() const{
      return status == "successful";
}
//Cancels an unfinished payment
void Payment::cancelPayment() {
      if (!isSuccessful()) { //only cancel if the payment has not already succeeded
            status = "cancelled";
      }
}//this does not refund a successful payment

//checks that  the amount is valid for a paid purchase
bool Payment::isValidAmount()const {
      //reject infinity, not a number, zero, and negative amounts
      return std::isfinite(amount) && amount > 0.0;
}
//returns the amount of customer needs to pay in pounds
double Payment::getAmount()const {
      return amount;
}
