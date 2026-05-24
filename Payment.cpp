#include "Payment.h"

    void UPI:: Pay(int Amount) {
        cout << "You have selected UPI option." << endl;
        cout << "Amount to pay: " << Amount << endl;

        // Loop runs indefinitely until a valid PIN is entered
        while (true) {
            try {
                cout << "Enter the Pin: ";
                cin >> Pin;

                if (Pin != hash) {
                    Passcount++;
                    if (Passcount == 3) {
                        throw std::runtime_error("Time Out, Payment Failed !!");
                    }
                    throw std::runtime_error("Wrong Password !");

                }

                // If no exception is thrown, payment succeeds
                cout << "Transaction Successful of amount: " << Amount << endl;
                Passcount = 0;
                return; // Exits the Pay function entirely
            }
            catch (const std::runtime_error& e) {
                // Catches the error internally and forces the loop to restart
                cout << "Error: " << e.what() << endl;
                if (Passcount == 3) {
                    throw;
                }
                cout << "Please enter your password again.\n" << endl;
            }
        }
    }

    void CreditCard:: Pay(int Amount)  {
        cout << "You have selected CreditCard option." << endl;
        cout << "Amount to pay: " << Amount << endl;

        // Loop runs indefinitely until a valid PIN is entered
        while (true) {
            try {
                cout << "Enter the Pin: ";
                cin >> Pin;

                if (Pin != hash) {
                    Passcount++;
                    if (Passcount == 3) {
                        throw std::runtime_error("Time Out, Payment Failed !!");
                    }
                    throw std::runtime_error("Wrong Password !");

                }

                // If no exception is thrown, payment succeeds
                cout << "Transaction Successful of amount: " << Amount << endl;
                Passcount = 0;
                return; // Exits the Pay function entirely
            }
            catch (const std::runtime_error& e) {
                // Catches the error internally and forces the loop to restart
                cout << "Error: " << e.what() << endl;
                if (Passcount == 3) {
                    throw;
                }
                cout << "Please enter your password again.\n" << endl;
            }
        }
    }



    void DebitCard::Pay(int Amount)  {
        cout << "You have selected CreditCard option." << endl;
        cout << "Amount to pay: " << Amount << endl;

        // Loop runs indefinitely until a valid PIN is entered
        while (true) {
            try {
                cout << "Enter the Pin: ";
                cin >> Pin;

                if (Pin != hash) {
                    Passcount++;
                    if (Passcount == 3) {
                        throw std::runtime_error("Time Out, Payment Failed !!");
                    }
                    throw std::runtime_error("Wrong Password !");

                }

                // If no exception is thrown, payment succeeds
                cout << "Transaction Successful of amount: " << Amount << endl;
                Passcount = 0;
                return; // Exits the Pay function entirely
            }
            catch (const std::runtime_error& e) {
                // Catches the error internally and forces the loop to restart
                cout << "Error: " << e.what() << endl;
                if (Passcount == 3) {
                    throw;
                }
                cout << "Please enter your password again.\n" << endl;
            }
        }
    }


    void Cash:: Pay(int Amount) {
        cout << "This is the COD order and you have to pay at the time of delivery , and pay amount is  : " << Amount << endl;
    }


//This is the payment factory which is used to centralized the logic for object creation .


     unique_ptr<Payment> PaymentFactory::CreatePayment(PaymentType type) {

        switch (type) {

        case PaymentType::UPI:
            return make_unique<UPI>();

        case PaymentType::CREDIT_CARD:
            return make_unique<CreditCard>();

        case PaymentType::DEBIT_CARD:
            return make_unique<DebitCard>();

        case PaymentType::CASH:
            return make_unique<Cash>();

        default:
            return nullptr;
        }
    }
