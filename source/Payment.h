
#ifndef GROUP10_PROJECT_EE2010_PAYMENT_H
#define GROUP10_PROJECT_EE2010_PAYMENT_H

#include <string> //This lets the code use string
class Payment { //parent class for cash, card, and Apple Pay payment
private:
    //amount the customer need to pay, in pounds
    double amount;
    std::string status; //The current payment state, such as pending or successful
    std::string paymentMethod;// method cash or card
    //Identifier supplied for this transaction
  int transactionID;

protected:
    //allows the child classes update the private payment statu
    void setStatus(const std::string& newStatus);
    bool isCancelled() const;// return true if the payment has been cancelled

public:
    //constructor sets up the payment starting detail
    Payment(double amount,
    const std::string& paymentMethod,
    int transactionID);

virtual ~Payment() = default;// allows safe destruction through a payment pointer
//Pure virtual method: each child class implement its own version
    //returns true if payment succeeds, or false otherwise
    virtual bool processPayment() = 0;

    void cancelPayment();//cancels unfinished payment; does not refund a successful one
    bool isValidAmount() const;//checks if the amount is finite and greater than zero
    double getAmount() const;//returns the amount the customer need to pay for
    bool isSuccessful() const;//returns true if the status is successful

};


#endif //GROUP10_PROJECT_EE2010_PAYMENT_H