# Cafe Order System

A C++ console application for managing cafe orders using custom linked list implementations.

## Build and Run

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o app
./app
```

---

## How the Program Works

The program uses three custom linked list templates and one domain class to simulate a cafe order workflow:

1. **`DoublyLinkedList<Order>` pendingOrders**  
   Queue of orders waiting to be fulfilled. Normal orders are added at the back; priority orders are inserted ahead of normal orders (FIFO among priority orders), so they are completed first.

2. **`SinglyLinkedList<Order>` completedOrders**  
   History of completed orders. Newly completed orders are appended to the back.

3. **`CircularLinkedList<std::string>` baristaStations**  
   Three barista stations that rotate. When an order is completed, it is assigned the current station, then `rotateNext()` advances to the next station for the following order.

4. **Menu loop**  
   The user enters 1–9 at each prompt. Each choice triggers a different action: add order (normal or priority), complete next order, cancel by id, display pending/completed/next station, or exit.

5. **Order ID**  
   Auto-incremented starting from 1000.

6. **Barista rotation**  
   Stations are preloaded as "Station 1", "Station 2", and "Station 3". Completing an order assigns the current station to that order, then rotates to the next.

---

## Header File Reference

### Order.h

| Member | Description | Where Used |
|--------|-------------|------------|
| Order (constructor) | Builds order with id, customerName, itemName, price, priority, stationAssigned | main.cpp:112 (create order); main.cpp:123 (placeholder for popFront) |
| printSummary() | Prints id, customer, item, price, priority, station | main.cpp:64 (orderPrinter lambda) for pending/completed display |

### DoublyLinkedList.h

| Method | Description | Where Used |
|--------|-------------|------------|
| pushBack | Append to back | main.cpp:113 (normal order) |
| pushFront | Prepend to front | Not used in main |
| insertAfterLastIf | Insert after last match in leading run (used for priority FIFO) | main.cpp:117 (priority order) |
| popFront | Remove and return front | main.cpp:124 (complete next order) |
| removeIf | Remove first match by predicate | main.cpp:142 (cancel by id) |
| findIf | Find first match | Not used in main |
| printForward | Traverse head to tail | main.cpp:152 (show pending forward) |
| printBackward | Traverse tail to head | main.cpp:158 (show pending backward) |
| size | Element count | Not used in main |
| isEmpty | True if empty | main.cpp:149, 156 |

### SinglyLinkedList.h

| Method | Description | Where Used |
|--------|-------------|------------|
| pushBack | Append to back | main.cpp:130 (add completed order) |
| printAll | Traverse and print | main.cpp:164 (show completed orders) |
| size | Element count | Not used in main |
| isEmpty | True if empty | main.cpp:163 |

### CircularLinkedList.h

| Method | Description | Where Used |
|--------|-------------|------------|
| pushBack | Append; first node = current | main.cpp:57-59 (preload 3 stations) |
| current | Data at current position | main.cpp:125 (assign station), 172 (show next station) |
| rotateNext | Advance to next node | main.cpp:126 (after completing order) |
| isEmpty | True if empty | main.cpp:170 |
| size | Element count | Not used in main |

---

## Example Session

Below is a sample interaction. User input is shown in bold; the rest is program output.

**Step 1: Add normal order (Alice, Latte, \$4.50)**

```
=== Cafe Order System ===
1. Add normal order
2. Add priority order
3. Complete next order
4. Cancel order by id
5. Show pending forward
6. Show pending backward
7. Show completed
8. Show next station to be assigned
9. Exit
Choice: 1
Customer name: Alice
Item name: Latte
Price: 4.50
Added normal order #1000.
```

**Step 2: Add priority order (Bob, Espresso, \$2.75)**

```
Choice: 2
Customer name: Bob
Item name: Espresso
Price: 2.75
Added priority order #1001.
```

**Step 3: Show pending forward** (Bob appears first because priority orders go to front)

```
Choice: 5
--- Pending orders (forward) ---
  Order #1001 | Bob | Espresso | $2.75 | Priority: Yes
  Order #1000 | Alice | Latte | $4.50 | Priority: No
```

**Step 4: Complete next order** (Bob is completed and assigned Station 1)

```
Choice: 3
Order #1001 completed and assigned to Station 1.
```

**Step 5: Show completed**

```
Choice: 7
--- Completed orders ---
  Order #1001 | Bob | Espresso | $2.75 | Priority: Yes | Station: Station 1
```

**Step 6: Show next station to be assigned** (rotation moved to Station 2)

```
Choice: 8
Next station to be assigned: Station 2
```

**Step 7: Add another normal order (Carol, Mocha, \$5.00)**

```
Choice: 1
Customer name: Carol
Item name: Mocha
Price: 5.00
Added normal order #1002.
```

**Step 8: Cancel order by id** (cancel Carol’s order 1002)

```
Choice: 4
Order id to cancel: 1002
Order #1002 cancelled.
```

**Step 9: Show pending forward** (only Alice remains)

```
Choice: 5
--- Pending orders (forward) ---
  Order #1000 | Alice | Latte | $4.50 | Priority: No
```

**Step 10: Exit**

```
Choice: 9
Goodbye.
```
