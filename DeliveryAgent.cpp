#include "DeliveryAgent.h"
#include "FoodDeliveryService.h"

DeliveryAgent:: DeliveryAgent(int id, string name, string phn, bool status) :AgentId(id), AgentName(name), AgentPhoneNo(phn), isAvailable(status) {}
    atomic<bool> isAvailable;
    int DeliveryAgent::GetAgetId()const { return AgentId; }
    string DeliveryAgent::GetAgentName()const { return AgentName; }
    string DeliveryAgent::GetAgentPhoneNo()const { return AgentPhoneNo; }
    void  DeliveryAgent::SetAvailability(bool value)
    {
        lock_guard<mutex> lock(m);
        isAvailable = value;
    }
    
    void  DeliveryAgent::AgentInfo() {
        cout << "Agent ID: " << GetAgetId()
            << "\nname: " << GetAgentName()
            << "\nAgent Contact Number: " << GetAgentPhoneNo()
            << endl;
        cout << "------------------------------------------------" << endl;
    }

    void DeliveryAgent::StartDelivering(FoodDeliveryService* system)
    {
        while (true)
        {
            Order* order = system->WaitForOrder();

            if (order == nullptr)
            {
                break;
            }
            order->SetAgent(this);
            cout << AgentName << " picked order\n";
            SetAvailability(false);

            order->UpdateStatus(OUT_FOR_DELIVERY);
            this_thread::sleep_for(chrono::seconds(5));
            order->UpdateStatus(DELIVERED);
            SetAvailability(true);
        }
    }