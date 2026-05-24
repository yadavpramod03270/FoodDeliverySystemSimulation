#pragma once
#include <iostream>
#include <string>   
#include <memory>
#include "Comman.h"
using namespace std;
class Payment {
public:
    virtual void Pay(int Amount) = 0;
    string hash = "1234";
    string Pin;
    int Passcount = 0;
    virtual ~Payment() = default;
};
class UPI : public Payment {
public:
    void Pay(int Amount) override;
};

class CreditCard :public Payment {
public:
    void Pay(int Amount) override;
};
class DebitCard :public Payment {
public:
    void Pay(int Amount) override;
};
class Cash :public Payment {
public:
    void Pay(int Amount)override;

};
//This is the payment factory which is used to centralized the logic for object creation .
class PaymentFactory {
public:

    static unique_ptr<Payment> CreatePayment(PaymentType type);
};

