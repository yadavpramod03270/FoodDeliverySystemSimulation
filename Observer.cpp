#include "Observer.h"


ConcreteObserver::ConcreteObserver(Customer* ne, DeliveryAgent* Agent, Restaurant* Shop) :name1(ne), AgentName1(Agent), Shop_Sys(Shop) {}
    void ConcreteObserver:: CurrentStatus(const string& Status){
        cout << name1->GetCustomerName() << " Current Order Status is: " << Status << endl;
        cout << AgentName1->GetAgentName() << " Current Order Status is: " << Status << endl;
        cout << Shop_Sys->RestaurantName() << " Current Order Status is: " << Status << endl;
    }

    void OrderStatusNotifier:: AddWhomeNotify(unique_ptr<Observer>obr) {
        Notifying.push_back(std::move(obr));
    }
    void OrderStatusNotifier:: NotifyingAboutOrder(string status) {
        for (const auto& x : Notifying) {
            x->CurrentStatus(status); // updating the current  update 
        }
    }
