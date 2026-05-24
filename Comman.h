#pragma once
#ifndef COMMON_H
#define COMMON_H
enum OrderStatus { PENDING, CONFIRMED, PREPARING, OUT_FOR_DELIVERY, DELIVERED, CANCELLED };
enum class FoodType { VEG, NONVEG, BOTH };
enum class PriceRange { LOW, MEDIUM, HIGH };
enum class Category { DRINK, FOOD, DESSERT };
enum class PaymentType {
    UPI,
    CREDIT_CARD,
    DEBIT_CARD,
    CASH
};
#endif