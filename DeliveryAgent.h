#pragma once
#include<iostream>
#include<string>
#include<thread>
#include<atomic>
#include<mutex>
using namespace std;
class FoodDeliveryService;
class DeliveryAgent {

    int AgentId;
    string AgentPhoneNo;
    string AgentName;
    mutex m;


public:
    DeliveryAgent(int id, string name, string phn, bool status);
    atomic<bool> isAvailable;
    int GetAgetId()const;
    string GetAgentName()const;
    string GetAgentPhoneNo()const;
    void SetAvailability(bool value);
    void StartDelivering(FoodDeliveryService* system);
    void AgentInfo();
};

