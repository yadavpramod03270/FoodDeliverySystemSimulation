#include "Order.h"

Order::Order(int id, Restaurant* s, DeliveryAgent* O_, Customer* p, unique_ptr<Payment> selec, OrderStatusNotifier* notifier)
        : OrderId(id), shop(s), O_agent(O_), person(p), SelectPaymentType(std::move(selec)), status(notifier) {
    }

    void Order:: AddItemsInOrder(unique_ptr<OrderItem> m) {
        o_items.push_back(std::move(m));
    }

    void Order:: RemoveItem(OrderItem* m) {
        o_items.erase(remove_if(o_items.begin(), o_items.end(),
            [&](const unique_ptr<OrderItem>& x) {
                return x.get() == m;
            }), o_items.end());
    }

    void Order:: ItemInOrder() {
        TotalPrice = 0;
        for (const auto& x : o_items) {
            x->SelectedItem();
            TotalPrice += x->item->GetPrice() * x->GetQuantity();
        }
    }

    void Order:: SetAgent(DeliveryAgent* agent) {
        O_agent = agent; //Set agent As Respect to their availability 
        cout << "\n===== Delivery Agent Assigned =====\n";
        O_agent->AgentInfo();
    }


    void Order:: CalculateTotal() {
        cout << "the total price of your order is: " << TotalPrice << endl;
    }
    void Order:: UpdateStatus(OrderStatus newStatus) {

        switch (newStatus) {
        case PENDING: status->NotifyingAboutOrder("PENDING"); break;
        case CONFIRMED: status->NotifyingAboutOrder("ACCEPTED"); break;
        case PREPARING: status->NotifyingAboutOrder("PREPARING"); break;
        case OUT_FOR_DELIVERY: status->NotifyingAboutOrder("OUT_FOR_DELIVERY"); break;
        case DELIVERED: status->NotifyingAboutOrder("DELIVERED"); break;
        case CANCELLED: status->NotifyingAboutOrder("CANCELLED"); break;
        }
    }

    int Order:: ProcessPayment() {
        try {
            SelectPaymentType->Pay(TotalPrice); //processing payment , and method will intithiate in order contructor
            return 1;
        }
        catch (...) {

            cout << "Payment Failed\n";
            return 0;

        }
    }


    void Order:: ShowOrderDetails() {
        cout << "===========ORDER INVOICE!!===========" << endl;
        cout << "============Customer Info!!========\n";
        person->CustomerInfo();

        cout << "============\nRestaurant Info========\n";
        shop->RestaurantDetails();

        cout << "=============\nItems in order========\n";
        ItemInOrder();

        CalculateTotal();

    }

