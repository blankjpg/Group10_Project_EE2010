//
// Created by anton on 14/11/2026.
//
#include "Payment.h"

//Constructor: sets up thee payment details when a child object is created
Payment::Payment(double amount, const std::string& paymentMethod,
    int transactionID)

      :amount(amount), //stores the amount in pounds
status("pending"),// the payment has not been processed yet
paymentMethod(paymentMethod),//stores the chosen payment method
transactionID(transactionID) {//stores the supplied transaction ID

}