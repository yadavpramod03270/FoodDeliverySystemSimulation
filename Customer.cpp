#include "Customer.h"
#include<iostream>

Customer::Customer(int id, string n, string no, string mail) :ID(id), Name(n), PhoneNo(no), MailId(mail) {}
    int Customer::GetCustomerId()const { return ID; }
    string Customer:: GetCustomerName()const { return Name; }
    string Customer:: GetPhoneNo()const { return PhoneNo; }
    string Customer:: GetMailId()const { return MailId; }

    void Customer:: CustomerInfo() {
        cout << "ID: " << GetCustomerId()
            << "\n name: " << GetCustomerName()
            << "\n Contact No.: " << GetPhoneNo()
            << "\n Email: " << GetMailId() << endl;
        cout << "------------------------------------------------" << endl;
    }
