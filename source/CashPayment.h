//
// Created by anton on 14/11/2026.
//

#ifndef GROUP10_PROJECT_EE2010_CASHPAYMENT_H
#define GROUP10_PROJECT_EE2010_CASHPAYMENT_H
#include "Payment.h"//this includes the parent payment class

//child class for cash payment
class CashPayment : public Payment{
private:
//total cash inserted by the customer in pounds
    double amountInserted;

public:
    //sets up the amount due, cash inserted and transaction ID
    CashPayment(double amount, double amountInserted, int transactionID);

//checks whether the cash payment can succeed
    bool processPayment() override;

    //returns the change due after a successful payment
    double calculateChange() const;
};


#endif //GROUP10_PROJECT_EE2010_CASHPAYMENT_H