#pragma once
#include <iostream>
#include <string>
using namespace std;
class Customer {
    string PhoneNo;
    string MailId;
    int ID;
    string Name;
public:

    Customer(int id, string n, string no, string mail);
    int GetCustomerId()const;
    string GetCustomerName()const;
    string GetPhoneNo()const;
    string GetMailId()const;

    void CustomerInfo();
    
};