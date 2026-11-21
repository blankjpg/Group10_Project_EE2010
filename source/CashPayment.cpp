//
// Created by anton on 14/11/2026.
//

#include "CashPayment.h"

//constructor: sets up the payment details and cash inserted
CashPayment::CashPayment(double amount, double amountInserted, int transactionID)

:Payment(amount, "cash", transactionID),//calls the parent constructor
amountInserted(amountInserted) { //stores the cash  inserted

}
