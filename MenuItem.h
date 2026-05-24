#pragma once
#include <iostream>
#include <string>
#include"Comman.h"
using namespace std;    
class MenuItem {

    int Price;
    string Description;
    bool Availability;
public:
    FoodType Type;      // veg / nonveg
    Category Categorys;  // drink / food / dessert
    int GetPrice()const;
    string GetDescription()const;
    bool CheckAvailability();

    MenuItem(int p, string des, bool available, FoodType t, Category c);
};
