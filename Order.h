#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Customer.h"
#include "DeliveryAgent.h"
#include "Restaurant.h"
#include "OrderItem.h"
#include"Payment.h"
#include"Observer.h"

//-------------------------------------------------------------------------------------------------
//This is the main  class for processing the order.("this class hold services about a  singal order")
//it holding the all info about order and adding item into the  order , and calculating the orderprice with quantity ,
//and assigning the agent and processing the payment .

////------------------------------------------------------------------------------------------------- 
// All the raw which is declared here ....because it using the data from that object , that,s why its not Owning them.
class Order {
    int OrderId;
    int TotalPrice = 0;

    Restaurant* shop;
    DeliveryAgent* O_agent;
    Customer* person;   // the order is taking reference ot it , means they can use function from these class, but they are not owning it       

    vector<unique_ptr<OrderItem>> o_items; //, order is owning order item and if order is dead , OrderItem will also be dead

    unique_ptr<Payment> SelectPaymentType;   // order owning the payment type
    OrderStatusNotifier* status;


public:
    Order(int id, Restaurant* s, DeliveryAgent* O_, Customer* p, unique_ptr<Payment> selec, OrderStatusNotifier* notifier);

    void AddItemsInOrder(unique_ptr<OrderItem> m);

    void RemoveItem(OrderItem* m);
    
    void ItemInOrder();

    void SetAgent(DeliveryAgent* agent);


    void CalculateTotal();
    void UpdateStatus(OrderStatus newStatus);

    int ProcessPayment();


    void ShowOrderDetails();
};


