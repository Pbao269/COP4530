#ifndef ORDER_H
#define ORDER_H

#include <iomanip>
#include <iostream>
#include <string>

/*
 * Order.h - Cafe order domain class.
 * Fields: id, customerName, itemName, price, priority, stationAssigned (set when completed).
 * Provides constructor and printSummary() for formatted output.
 */

class Order {
public:
    int id;
    std::string customerName;
    std::string itemName;
    double price;
    bool priority;
    std::string stationAssigned;

    // Constructs an order with the given fields; stationAssigned defaults to empty.
    Order(int id, const std::string& customerName, const std::string& itemName,
          double price, bool priority, const std::string& stationAssigned = "")
        : id(id), customerName(customerName), itemName(itemName), price(price),
          priority(priority),           stationAssigned(stationAssigned) {}

    // Prints id, customer, item, price (2 decimals), priority, and station if assigned.
    void printSummary() const {
        std::cout << "  Order #" << id << " | " << customerName << " | "
                  << itemName << " | $" << std::fixed << std::setprecision(2)
                  << price << " | Priority: " << (priority ? "Yes" : "No");
        if (!stationAssigned.empty()) {
            std::cout << " | Station: " << stationAssigned;
        }
        std::cout << "\n";
    }
};

#endif
