#include "FoodDeliveryService.h"
//FoodDeliveryService: This is the main system , which will create order aur will place order.
//The system will own Customer, Restorant,DeliveryAgent, Orders.
// The system should be one thats why i have used singleton design pattern 

FoodDeliveryService::FoodDeliveryService() {}


    FoodDeliveryService& FoodDeliveryService::GetInstance() {
        static FoodDeliveryService Instance;
        return Instance;
    }


    void FoodDeliveryService:: AddCustomer(unique_ptr<Customer> c)
    {
        Customers.push_back(std::move(c));
    }

    void FoodDeliveryService:: AddRestaurant(unique_ptr<Restaurant>r) {

        Restaurants.push_back(std::move(r));

    }

    void FoodDeliveryService:: AddAgent(unique_ptr<DeliveryAgent>d) {
        DeliveryAgents.push_back(std::move(d));

    }
    void FoodDeliveryService:: AddOrder(unique_ptr<Order>order) {

        Orders.push_back(std::move(order));

    }

    //=============================Search Restorant and filter as per your Requirement
    vector<Restaurant*> FoodDeliveryService:: SearchRestaurant(string Location, FoodType Type, float MinRating, PriceRange Price)
    {
        vector<Restaurant*> Result;

        for (const auto& res : Restaurants) {

            if (res->RestaurantLocation() == Location &&
                (res->FoodType1 == Type || res->FoodType1 == FoodType::BOTH) && res->RestaurantRating() >= MinRating && res->PriceRanges == Price)
            {
                Result.push_back(res.get());
            }

        }

        return Result;
    }
    // create multiple order and then we can add details here for every order , in that way we can call in proper structured way 
    Order* FoodDeliveryService:: PlaceOrder(int Id, Customer* c, Restaurant* selectedRestaurant, unique_ptr<Payment> p, OrderStatusNotifier* status)
    {
        if (!selectedRestaurant) {
            cout << "Invalid restaurant\n";
            return nullptr;
        }

        DeliveryAgent* agent = nullptr;

        auto createOrder = make_unique<Order>(Id, selectedRestaurant, agent, c, std::move(p), status);

        Order* rawPtr = createOrder.get();



        Orders.push_back(std::move(createOrder));

        return rawPtr;
    }
    void FoodDeliveryService:: StopService()
    {
        {
            lock_guard<mutex> lock(orderMutex);
            stopProcessing = true;
        }

        partnerCV.notify_all();
    }
    void FoodDeliveryService:: AssignDelivery(Order* order)
    {
        {
            lock_guard<mutex> lock(orderMutex);
            pendingOrders.push(order);
        }

        partnerCV.notify_one();
    }
    Order* FoodDeliveryService:: WaitForOrder()
    {
        unique_lock<mutex> lock(orderMutex);

        partnerCV.wait(lock, [&] {
            return !pendingOrders.empty() || stopProcessing;
            });

        if (stopProcessing && pendingOrders.empty())
        {
            return nullptr;
        }

        Order* order = pendingOrders.front();
        pendingOrders.pop();

        return order;
    }

    Order* FoodDeliveryService:: CreateFullOrder(int Id, Customer* c, Restaurant* selectedRestaurant, unique_ptr<Payment> p, OrderStatusNotifier* status, vector<pair<MenuItem*, int>> items)
    {
        Order* order = PlaceOrder(Id, c, selectedRestaurant, std::move(p), status);

        if (!order) {
            cout << "Order creation failed\n";
            return nullptr;
        }

        for (auto& item : items) {
            order->AddItemsInOrder(make_unique<OrderItem>(item.first, item.second));
        }

        return order;
    }


