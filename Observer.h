#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Customer.h"
#include "DeliveryAgent.h"
#include "Restaurant.h"


//-------------------------------------------------------------------------------------------------
//This is the Notifier , it will notify to all the observer who needs to get notify about the order status , and this fallow the observer design pattern .
//-------------------------------------------------------------------------------------------------
class Observer {
public:
    virtual void CurrentStatus(const string& Status) = 0;
    virtual ~Observer() = default;
};
class ConcreteObserver :public Observer {
    Customer* name1;
    DeliveryAgent* AgentName1;
    Restaurant* Shop_Sys;
public:
    ConcreteObserver(Customer* ne, DeliveryAgent* Agent, Restaurant* Shop);
    void CurrentStatus(const string& Status)override;
};
class OrderStatusNotifier {

    vector<unique_ptr<Observer>>Notifying; // Adding all the object whoome have to notify
public:
    void AddWhomeNotify(unique_ptr<Observer>obr);
    void NotifyingAboutOrder(string status);
    
};