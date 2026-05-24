#include "OrderItem.h"


OrderItem::OrderItem(MenuItem* m, int q) : item(m), Quantity(q) {}
    int OrderItem:: GetQuantity()const  { return Quantity; }
    void OrderItem:: SelectedItem() {
        cout << "Price: " << item->GetPrice()
            << "\nItem name: " << item->GetDescription()
            << "\nQuantity: " << GetQuantity() << endl;
        cout << "------------------------------------------------" << endl;
    }
