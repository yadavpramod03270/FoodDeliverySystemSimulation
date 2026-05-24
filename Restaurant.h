#pragma once
#include <iostream>
#include <vector>   
#include <memory>   
#include "MenuItem.h"   

class Restaurant {
    vector<unique_ptr<MenuItem>> Menus;
    int Id;
    string Name;
    string Address;
    string Location;
    float Rating;

public:
    FoodType FoodType1;
    PriceRange PriceRanges;

    Restaurant(int ids, string n, FoodType fType, string addrs, float rate, PriceRange price, string loc);

    int RestaurantId()const;
    string RestaurantName()const;
    string RestaurantAddress()const;
    string RestaurantLocation()const;
    float RestaurantRating()const;


    void AddItemsInMenu(unique_ptr<MenuItem> m);

    vector<MenuItem*> FilterMenu(FoodType type, int MinPrice, int MaxPrice, Category category);     

    const vector<unique_ptr<MenuItem>>& GetMenu() const;   
 

    void RestaurantDetails();
};
