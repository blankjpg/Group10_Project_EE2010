//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_CARDPAYMENT_H
#define GROUP10_PROJECT_EE2010_CARDPAYMENT_H
#include "Payment.h"
#include <string>
//child class for card payments
class CardPayment : public Payment{
private:
   //stores the last four digits of the card number
    std::string cardLastFour;

public:
    //constructor: sets up the amount due, card details and transaction ID
    CardPayment(double amount, const std::string& cardLastFour, int transactionID);
//provides the card specific payment processing
    bool processPayment() override;

};


#endif //GROUP10_PROJECT_EE2010_CARDPAYMENT_H