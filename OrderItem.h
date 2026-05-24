#pragma once
#include<iostream>
#include "MenuItem.h"
using namespace std;
class OrderItem {
public:
    MenuItem* item;   // this should be raw pointer because this is using the MenuItem from Restaurant so ownership not allowed
    int Quantity;

    OrderItem(MenuItem* m, int q);
    int GetQuantity()const;
    void SelectedItem();
};

