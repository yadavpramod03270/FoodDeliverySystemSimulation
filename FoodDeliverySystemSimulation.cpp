#include <iostream>
#include "FoodDeliveryService.h"
#include "Customer.h"
#include "Restaurant.h"
#include "DeliveryAgent.h"
#include "MenuItem.h"
#include "Order.h"
#include "Payment.h"
#include "Observer.h"
using namespace std;

int main()
{
    auto& systems = FoodDeliveryService::GetInstance();

    // -------------------- Customers --------------------
    auto c1 = make_unique<Customer>(1, "pramod", "789456", "mail"); // creating customer and c1 owns the customer
    Customer* c1_ptr = c1.get();  //You gave address of the OBJECT inside c1
    systems.AddCustomer(std::move(c1)); // now pass the ownership to the system 
    /*
    1. Create object (owner)
    2. Take reference (user)
    3. Transfer ownership

    Real World Anology :
    You buy bike
    You note down its number(reference)
    You transfer ownership to company

    Now:
    Company owns bike
    You still know bike number
    */

    auto c2 = make_unique<Customer>(2, "pradeep", "7892546", "mail");
    Customer* c2_ptr = c2.get();
    systems.AddCustomer(std::move(c2));

    // -------------------- Restaurant --------------------
    auto r1 = make_unique<Restaurant>(1, "royal food", FoodType::VEG, "delhi", 4.5, PriceRange::MEDIUM, "delhi");
    Restaurant* r1_ptr = r1.get();

    // add menu BEFORE move
    r1_ptr->AddItemsInMenu(make_unique<MenuItem>(100, "coffee", true, FoodType::VEG, Category::DRINK));
    r1_ptr->AddItemsInMenu(make_unique<MenuItem>(200, "pizza", true, FoodType::VEG, Category::FOOD));
    r1_ptr->AddItemsInMenu(make_unique<MenuItem>(100, "chai", true, FoodType::VEG, Category::DRINK));
    r1_ptr->AddItemsInMenu(make_unique<MenuItem>(100, "bread", true, FoodType::VEG, Category::FOOD));

    systems.AddRestaurant(std::move(r1));

    // -------------------- Agent --------------------
    auto agent1 = make_unique<DeliveryAgent>(1, "raam", "123", 1);
    DeliveryAgent* agent1_ptr = agent1.get();
    systems.AddAgent(std::move(agent1));

    // -------------------- Notifier --------------------
    auto notifier = make_unique<OrderStatusNotifier>();
    notifier->AddWhomeNotify(make_unique<ConcreteObserver>(c1_ptr, agent1_ptr, r1_ptr)); //whoome have to notify
    OrderStatusNotifier* notifier_ptr = notifier.get();

    auto results = systems.SearchRestaurant("delhi", FoodType::VEG, 3.0, PriceRange::MEDIUM);
    if (results.empty()) {
        cout << "No restaurant found\n";
        return 0;
    }
    Restaurant* selectedRestaurant = results[0];
    //restaurant-->{ [menu][SelectedItem],quantity}
    vector<pair<MenuItem*, int>> items = {
        {selectedRestaurant->GetMenu()[0].get(), 2},
        {selectedRestaurant->GetMenu()[1].get(), 1}
    };
    auto payment1 = PaymentFactory::CreatePayment(PaymentType::UPI);
    Order* o1 = systems.CreateFullOrder(1, c1_ptr, selectedRestaurant, std::move(payment1), notifier_ptr, items);
    o1->ShowOrderDetails();
    if (o1->ProcessPayment() == 0) {
        cout << "payment faild and order can not be proceed!!";
    }
    else {
        cout << "\n===== Order Placed Successfully =====\n";
        if (o1) {
            o1->UpdateStatus(CONFIRMED);
        }

        o1->UpdateStatus(PREPARING);
        systems.AssignDelivery(o1);
        thread agentThread(
            &DeliveryAgent::StartDelivering,
            agent1_ptr,
            &systems
        );

        systems.StopService();
        agentThread.join();

    }
    return 0;
}
