# 🍔 Food Delivery System — C++

A console-based food delivery simulation built in **Modern C++ (C++17)**, demonstrating real-world application of core **Object-Oriented Design Patterns**, **multithreading**, and **smart pointer memory management**.

> The codebase mirrors real-world backend architecture decisions — clean ownership semantics, thread-safe dispatch, and runtime-swappable strategies.

---

## 📐 Architecture Overview

```
FoodDeliveryService  (Singleton — central system)
│
├── Customer
├── Restaurant
│   └── MenuItem[]
├── DeliveryAgent       (runs on a separate thread)
├── Order
│   ├── OrderItem[]
│   ├── Payment         (Strategy Pattern)
│   └── OrderStatusNotifier  (Observer Pattern)
└── PaymentFactory      (Factory Pattern)
```

---

## 🧩 Design Patterns Used

| Pattern | Where Applied | Why |
|---|---|---|
| **Singleton** | `FoodDeliveryService` | One central system managing all entities |
| **Factory** | `PaymentFactory` | Decouples payment object creation from usage |
| **Strategy** | `Payment` hierarchy (UPI, CreditCard, DebitCard, Cash) | Swap payment method at runtime without changing Order logic |
| **Observer** | `OrderStatusNotifier` + `ConcreteObserver` | Push status updates to Customer, Restaurant, and Agent simultaneously |

---

## ⚙️ Key C++ Concepts Demonstrated

- **Smart Pointers** — `unique_ptr` used throughout; raw pointers used only for non-owning references (borrowing semantics)
- **Move Semantics** — ownership transferred via `std::move` when passing into containers
- **Multithreading** — `DeliveryAgent::StartDelivering()` runs on a dedicated `std::thread`
- **Synchronization** — `std::mutex`, `std::condition_variable`, and `std::atomic<bool>` for thread-safe order dispatch
- **Exception Handling** — Payment failures propagate via `std::runtime_error`; caught and re-thrown on 3 wrong attempts
- **Polymorphism** — `Payment` and `Observer` use pure virtual interfaces
- **STL** — `vector`, `queue`, `algorithm` (`remove_if`, `erase`)

---

## 🗂️ Class Responsibilities

### `FoodDeliveryService` *(Singleton)*
Central orchestrator. Owns all `Customer`, `Restaurant`, `DeliveryAgent`, and `Order` objects. Exposes:
- `SearchRestaurant()` — filter by location, food type, rating, price range
- `CreateFullOrder()` — builds a complete order with items in one call
- `AssignDelivery()` / `WaitForOrder()` — producer-consumer queue for agent dispatch

### `Restaurant` + `MenuItem`
Restaurant owns its menu (`unique_ptr<MenuItem>`). Supports `FilterMenu()` by food type, price range, and category (DRINK / FOOD / DESSERT).

### `Order`
Holds non-owning raw pointers to `Customer`, `Restaurant`, `DeliveryAgent` (it uses them, doesn't own them). Owns `OrderItem[]` and the selected `Payment` strategy.

### `Payment` *(Strategy)*
Abstract base with `Pay(int Amount)`. Subclasses: `UPI`, `CreditCard`, `DebitCard`, `Cash`. Locks out after 3 incorrect PIN attempts using exception propagation.

### `DeliveryAgent` *(Threaded)*
Runs `StartDelivering()` in a background thread. Waits on `condition_variable` for pending orders, picks them up, simulates delivery delay (`sleep_for`), and marks itself available again.

### `OrderStatusNotifier` *(Observer)*
Maintains a list of `Observer` instances. Calls `CurrentStatus()` on all of them whenever order state changes (PENDING → CONFIRMED → PREPARING → OUT_FOR_DELIVERY → DELIVERED).

---

## 🔄 Order Lifecycle

```
PlaceOrder()
    │
    ▼
PENDING ──► CONFIRMED ──► PREPARING
                                │
                                ▼
                      AssignDelivery()  ──►  Agent thread picks up
                                                │
                                                ▼
                                        OUT_FOR_DELIVERY
                                                │
                                        (5 second simulation)
                                                │
                                                ▼
                                           DELIVERED
```

---

## 🧵 Concurrency Model

```
Main Thread                      Agent Thread
─────────────────────────────────────────────────────
PlaceOrder()
AssignDelivery(order)  ──push──►  queue
notify_one()           ──────────►  WaitForOrder() wakes
                                    SetAgent(this)
                                    UpdateStatus(OUT_FOR_DELIVERY)
                                    sleep_for(5s)
                                    UpdateStatus(DELIVERED)
StopService()          ──────────►  WaitForOrder() returns nullptr
agentThread.join()                  thread exits
```

A `condition_variable` + `mutex` pair guards the `pendingOrders` queue. `atomic<bool> isAvailable` on `DeliveryAgent` is updated without holding the mutex.

---

## 🚀 Build & Run

**Requirements:** C++17 compiler, MSVC / GCC / Clang

### Visual Studio (Windows)
1. Create a new **Console Application** project
2. Replace `main.cpp` with the source files
3. Set standard to **C++17** → Project Properties → C/C++ → Language → C++ Language Standard
4. Build and run (`Ctrl+F5`)

### GCC / Clang (Linux / macOS)
```bash
g++ -std=c++17 -pthread -o food_delivery main.cpp
./food_delivery
```

---

## 💳 Payment PIN (for testing)

All payment methods use PIN `1234` (hardcoded for demo). Three wrong attempts throw a `runtime_error` and cancel the transaction.

---

## 📁 Project Structure

```
food-delivery-cpp/
│
├── Customer.h / Customer.cpp
├── MenuItem.h / MenuItem.cpp
├── Restaurant.h / Restaurant.cpp
├── Order.h / Order.cpp
├── OrderItem.h / OrderItem.cpp
├── Payment.h / Payment.cpp          # UPI, CreditCard, DebitCard, Cash
├── PaymentFactory.h
├── DeliveryAgent.h / DeliveryAgent.cpp
├── Observer.h                        # Observer + OrderStatusNotifier
├── FoodDeliveryService.h / FoodDeliveryService.cpp
└── main.cpp
```

> The single-file version (`main.cpp`) is provided for quick review. The `.h`/`.cpp` split version is structured for Visual Studio.

---

## 👤 Author

**Pramod** — C++ Developer