#include "MenuItem.h"
#include"Comman.h"

    FoodType Type;      // veg / nonveg
    Category Categorys;  // drink / food / dessert
    int MenuItem:: GetPrice()const { return Price; }
    string MenuItem::GetDescription()const { return Description; }
    bool MenuItem::CheckAvailability() { return Availability; }

    MenuItem::MenuItem(int p, string des, bool available, FoodType t, Category c)
        : Price(p), Description(des), Availability(available), Type(t), Categorys(c) {
    }

