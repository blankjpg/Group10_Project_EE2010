//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_APPLEPAYPAYMENT_H
#define GROUP10_PROJECT_EE2010_APPLEPAYPAYMENT_H
#include "Payment.h"
#include <string>

class ApplePayPayment : public Payment{
private:
    //stores the payment token used in the simulation
    std::string paymentToken;

public:
   //constructor: sets up the amount due, token and transaction
ApplePayPayment(double amount, const std::string& paymentToken, int transactionID);
//provides the simulated Apple Pay payment processing
    bool processPayment() override;
};

#endif //GROUP10_PROJECT_EE2010_APPLEPAYPAYMENT_H