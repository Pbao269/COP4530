/*
 * Cafe Order System - Console menu for managing cafe orders.
 * Build: g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o app
 * Run: ./app
 *
 * Usage: Enter 1-9 for each prompt. Normal orders queue at back; priority orders stay ahead of normal orders.
 * Completing an order assigns the current barista station and rotates to the next.
 */

#include "CircularLinkedList.h"
#include "DoublyLinkedList.h"
#include "Order.h"
#include "SinglyLinkedList.h"

#include <iostream>
#include <string>


namespace {

// Reads a line from stdin into out. Returns false on failure.
bool readLine(std::string& out) {
    if (!std::getline(std::cin, out)) return false;
    return true;
}

// Parses string s to double, stores in out. Returns true on success.
bool parseDouble(const std::string& s, double& out) {
    try {
        size_t pos;
        out = std::stod(s, &pos);
        return pos == s.size() || (pos < s.size() && s[pos] == ' ');
    } catch (...) {
        return false;
    }
}

// Parses string s to int, stores in out. Returns true on success.
bool parseInt(const std::string& s, int& out) {
    try {
        size_t pos;
        out = static_cast<int>(std::stol(s, &pos));
        return pos == s.size() || (pos < s.size() && s[pos] == ' ');
    } catch (...) {
        return false;
    }
}

}


// Entry point. Runs the cafe order system menu loop.
int main() {
    DoublyLinkedList<Order> pendingOrders;
    SinglyLinkedList<Order> completedOrders;
    CircularLinkedList<std::string> baristaStations;

    baristaStations.pushBack("Station 1");
    baristaStations.pushBack("Station 2");
    baristaStations.pushBack("Station 3");

    int nextOrderId = 1000;

    auto orderPrinter = [](const Order& o) { o.printSummary(); };


    while (true) {
        std::cout << "\n=== Cafe Order System ===\n"
                  << "1. Add normal order\n"
                  << "2. Add priority order\n"
                  << "3. Complete next order\n"
                  << "4. Cancel order by id\n"
                  << "5. Show pending forward\n"
                  << "6. Show pending backward\n"
                  << "7. Show completed\n"
                  << "8. Show next station to be assigned\n"
                  << "9. Exit\n"
                  << "Choice: ";

        std::string line;
        if (!readLine(line)) break;

        int choice;
        if (!parseInt(line, choice) || choice < 1 || choice > 9) {
            std::cout << "Invalid choice. Enter 1-9.\n";
            continue;
        }

        if (choice == 9) {
            std::cout << "Goodbye.\n";
            break;
        }

        // Add order (1=normal, 2=priority)
        if (choice == 1 || choice == 2) {
            std::string customerName, itemName;
            double price;

            std::cout << "Customer name: ";
            if (!readLine(customerName)) break;

            std::cout << "Item name: ";
            if (!readLine(itemName)) break;

            std::cout << "Price: ";
            if (!readLine(line)) break;
            if (!parseDouble(line, price) || price < 0) {
                std::cout << "Invalid price. Enter a non-negative number.\n";
                continue;
            }

            Order order(nextOrderId++, customerName, itemName, price, choice == 2);
            if (choice == 1) {
                pendingOrders.pushBack(order);
                std::cout << "Added normal order #" << order.id << ".\n";
            } else {
                pendingOrders.insertAfterLastIf(
                    [](const Order& o) { return o.priority; }, order);
                std::cout << "Added priority order #" << order.id << ".\n";
            }
        // Complete next order, assign station, rotate barista
        } else if (choice == 3) {
            Order order(0, "", "", 0.0, false);
            if (!pendingOrders.popFront(order)) {
                std::cout << "No pending orders to complete.\n";
                continue;
            }
            order.stationAssigned = baristaStations.current();
            baristaStations.rotateNext();
            completedOrders.pushBack(order);
            std::cout << "Order #" << order.id << " completed and assigned to "
                      << order.stationAssigned << ".\n";
        // Cancel order by id
        } else if (choice == 4) {
            std::cout << "Order id to cancel: ";
            if (!readLine(line)) break;
            int id;
            if (!parseInt(line, id)) {
                std::cout << "Invalid id.\n";
                continue;
            }
            if (pendingOrders.removeIf([id](const Order& o) { return o.id == id; })) {
                std::cout << "Order #" << id << " cancelled.\n";
            } else {
                std::cout << "Order #" << id << " not found in pending orders.\n";
            }
        // Display: pending forward/backward, completed, or next station
        } else if (choice == 5) {
            if (pendingOrders.isEmpty()) {
                std::cout << "No pending orders.\n";
            } else {
                std::cout << "--- Pending orders (forward) ---\n";
                pendingOrders.printForward(orderPrinter);
            }
        } else if (choice == 6) {
            if (pendingOrders.isEmpty()) {
                std::cout << "No pending orders.\n";
            } else {
                std::cout << "--- Pending orders (backward) ---\n";
                pendingOrders.printBackward(orderPrinter);
            }
        } else if (choice == 7) {
            if (completedOrders.isEmpty()) {
                std::cout << "No completed orders.\n";
            } else {
                std::cout << "--- Completed orders ---\n";
                completedOrders.printAll(orderPrinter);
            }
        } else if (choice == 8) {
            if (baristaStations.isEmpty()) {
                std::cout << "No stations configured.\n";
            } else {
                std::cout << "Next station to be assigned: "
                          << baristaStations.current() << "\n";
            }
        }
    }

    return 0;
}
