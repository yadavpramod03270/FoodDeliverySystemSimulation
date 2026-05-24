#pragma once
#include <vector>
#include <memory>
#include <queue>
#include "Customer.h"
#include "DeliveryAgent.h"
#include "Restaurant.h"
#include "OrderItem.h"
#include"Payment.h"
#include"Observer.h"
#include "Order.h"
using namespace std;
//FoodDeliveryService: This is the main system , which will create order aur will place order.
//The system will own Customer, Restorant,DeliveryAgent, Orders.
// The system should be one thats why i have used singleton design pattern 
class FoodDeliveryService {

    vector<unique_ptr<Customer>>Customers;
    vector<unique_ptr<Restaurant>>Restaurants;
    vector<unique_ptr<DeliveryAgent>>DeliveryAgents;
    vector<unique_ptr<Order>>Orders;
    queue<Order*> pendingOrders;
    mutex orderMutex;
    condition_variable partnerCV;
    bool stopProcessing = false;
    // food delivery system own Customers,Restaurants,DeliveryAgents,Orders
    FoodDeliveryService();
public:

    static FoodDeliveryService& GetInstance();
    FoodDeliveryService& operator=(const FoodDeliveryService&) = delete;
    FoodDeliveryService(const FoodDeliveryService&) = delete;


    void AddCustomer(unique_ptr<Customer> c);

    void AddRestaurant(unique_ptr<Restaurant>r);

    void AddAgent(unique_ptr<DeliveryAgent>d);
    void AddOrder(unique_ptr<Order>order);

    //=============================Search Restorant and filter as per your Requirement
    vector<Restaurant*> SearchRestaurant(string Location, FoodType Type, float MinRating, PriceRange Price);
    
    // create multiple order and then we can add details here for every order , in that way we can call in proper structured way 
    Order* PlaceOrder(int Id, Customer* c, Restaurant* selectedRestaurant, unique_ptr<Payment> p, OrderStatusNotifier* status);
    
    void StopService();
    void AssignDelivery(Order* order);
   
    Order* WaitForOrder();
    
    Order* CreateFullOrder(int Id, Customer* c, Restaurant* selectedRestaurant, unique_ptr<Payment> p, OrderStatusNotifier* status, vector<pair<MenuItem*, int>> items);
    

};

