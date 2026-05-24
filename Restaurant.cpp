#include "Restaurant.h"


Restaurant::Restaurant(int ids, string n, FoodType fType, string addrs, float rate, PriceRange price, string loc)
        : Id(ids), Name(n), FoodType1(fType), Address(addrs), Rating(rate), PriceRanges(price), Location(loc) {
    }
int Restaurant:: RestaurantId()const { return Id; }
string Restaurant:: RestaurantName()const { return Name; }
string Restaurant:: RestaurantAddress()const { return Address; }
string Restaurant:: RestaurantLocation()const { return Location; }
float Restaurant:: RestaurantRating()const { return Rating; }

    void Restaurant::AddItemsInMenu(unique_ptr<MenuItem> m) {
        Menus.push_back(std::move(m)); // Adding the Item inside a vector
    }

    vector<MenuItem*> Restaurant::FilterMenu(FoodType type, int MinPrice, int MaxPrice, Category category) {
        vector<MenuItem*> Result;

        for (const auto& item : Menus) {
            if (item->CheckAvailability() &&
                item->Type == type &&
                item->GetPrice() >= MinPrice &&
                item->GetPrice() <= MaxPrice &&
                item->Categorys == category)
            {
                Result.push_back(item.get());
            }
        }

        return Result;
    }

    const vector<unique_ptr<MenuItem>>& Restaurant::GetMenu() const {
        return Menus;
    }

    void Restaurant::RestaurantDetails() {
        cout << "===========Order Accepted By Restaurant=================" << endl;
        cout << "Restaurant ID: " << RestaurantId()
            << "\nRestaurant Name: " << RestaurantName()
            << "\nRestaurant Address: " << RestaurantAddress()
            << "\nRestaurant Rating: " << RestaurantRating()
            << "\nRestaurant Location: " << RestaurantLocation() << endl;
        cout << "------------------------------------------------" << endl;
    }

