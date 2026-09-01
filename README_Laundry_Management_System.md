# 🧺 Hostel Laundry Management System

A **C++ console-based Hostel Laundry Management System** designed to
manage student laundry requests, subscription-based discounts, laundry
order status, receipts, and admin operations.

## 📌 Project Overview

The system provides two main panels:

-   **User Panel** -- Students can register/login, place laundry
    requests, track their laundry status, and print receipts.
-   **Admin Panel** -- Administrators can view all laundry requests and
    update their status.

Student information is stored in a local `users.txt` file, while laundry
requests are maintained during the program's execution.

## ✨ Features

### 👤 User Panel

-   Register new students
-   Recognize returning students using their Scholar ID
-   Store student details:
    -   Name
    -   Room number
    -   Hostel number
    -   Scholar ID
    -   Subscription plan
-   Place laundry requests
-   Select different clothing types and quantities
-   Automatically calculate laundry charges
-   Apply subscription discounts
-   Track laundry request status
-   Print detailed laundry receipts

### 🔐 Admin Panel

-   Admin authentication
-   View all laundry requests
-   Update the status of a laundry request

### 💳 Subscription Plans

  Plan        Discount
  --------- ----------
  None              0%
  Basic            10%
  Premium          20%

### 👕 Laundry Pricing

  Cloth Type     Price per Item
  ------------ ----------------
  Shirt                     ₹10
  Pant                      ₹15
  Bedsheet                  ₹25
  Other                     ₹20

### 🔄 Order Status

Laundry requests can move through the following statuses:

1.  **Pending**
2.  **Washing**
3.  **Ironing**
4.  **Ready for Pickup**
5.  **Delivered**

The expected delivery date is calculated as **2 days after the request
timestamp**.

## 🧾 Receipt Generation

Each receipt contains:

-   Request ID
-   Date and time
-   Current order status
-   Student name
-   Room number
-   Hostel number
-   Subscription plan
-   Cloth type
-   Quantity
-   Price per item
-   Amount for each item
-   Total before discount
-   Discount amount
-   Final price

The final price is calculated using:

``` text
Original Total = Σ (Quantity × Price per Item)

Discount Amount = Original Total × Discount Rate

Final Price = Original Total − Discount Amount
```

## 🏗️ Project Structure

``` text
Laundry-Management-System/
│
├── washerman.cpp
├── users.txt
└── README.md
```

> `users.txt` is created/updated by the program to store registered
> student information.

## 🛠️ Technologies Used

-   **C++**
-   Object-Oriented Programming (OOP)
-   File Handling
-   STL `vector`
-   STL `map`
-   Date and Time Handling
-   Console-based User Interface

## 🧠 OOP Concepts Used

The project demonstrates several core C++ concepts:

### Classes and Objects

The `LaundryRequest` and `LaundrySystem` classes are used to model
laundry requests and manage the overall system.

### Encapsulation

Student information, clothing items, request IDs, order status, and
timestamps are maintained as class/struct data members.

### Inheritance-ready Design

`LaundryRequest` contains virtual functions such as `updateStatus()`,
`printReceipt()`, and `showStatus()`, providing a foundation for
polymorphic extensions.

### Structures

Two structures are used:

-   `Student` -- stores student information and subscription details.
-   `ClothItem` -- stores clothing type, quantity, and price.

### Enumerations

The system uses enums for:

``` cpp
enum SubscriptionPlan { NONE, BASIC, PREMIUM };
```

and

``` cpp
enum OrderStatus { PENDING, WASHING, IRONING, READY, DELIVERED };
```

## 🔄 System Workflow

``` text
                ┌───────────────────┐
                │   Main Menu       │
                └─────────┬─────────┘
                          │
             ┌────────────┴────────────┐
             │                         │
             ▼                         ▼
      ┌──────────────┐          ┌──────────────┐
      │  User Panel  │          │ Admin Panel  │
      └──────┬───────┘          └──────┬───────┘
             │                         │
      ┌──────┼─────────┐          Authentication
      │      │         │                 │
      ▼      ▼         ▼                 ▼
   Place   Track    Receipt       View Requests
  Request  Status   Printing            │
      │                                ▼
      │                         Update Status
      ▼
 Calculate Price
      │
      ▼
 Apply Discount
      │
      ▼
 Generate Request ID
```

## 🔑 Admin Login

The current implementation uses fixed admin credentials:

``` text
Username: admin
Password: laundry123
```

> **Note:** These credentials are hard-coded in the source code and are
> intended for demonstration purposes.

## ▶️ How to Run

### 1. Clone the Repository

``` bash
git clone <your-repository-url>
cd <your-project-folder>
```

### 2. Compile the Program

Using `g++`:

``` bash
g++ washerman.cpp -o laundry
```

### 3. Run the Program

On Windows:

``` bash
laundry.exe
```

On Linux/macOS:

``` bash
./laundry
```

Make sure the program has permission to create and modify `users.txt` in
its working directory.

## 📋 Example User Flow

``` text
1. Select User Panel
2. Enter Scholar ID
3. Register if the student is new
4. Select a subscription plan
5. Select clothing types and quantities
6. Place the laundry request
7. Receive a Request ID
8. Use the Request ID to track status
9. Print the laundry receipt
```

## 📋 Example Admin Flow

``` text
1. Select Admin Panel
2. Enter admin credentials
3. View all laundry requests
4. Select a Request ID
5. Update its status
```

## 📁 Data Storage

Student records are stored in `users.txt`.

The program stores:

``` text
Room Number | Name | Hostel Number | Scholar ID | Subscription Plan
```

Laundry requests are stored in memory while the application is running.
They are not written to a persistent request/order file by the current
implementation.

## ⚠️ Current Limitations

-   Admin credentials are hard-coded.
-   Laundry request data is not persisted after the program exits.
-   Request IDs start from `1` each time the program starts.
-   Input validation for invalid subscription names, quantities, status
    values, and other user input is limited.
-   The system is console-based and does not provide a graphical or web
    interface.

## 🚀 Possible Future Improvements

-   Add persistent storage for laundry requests
-   Use a database such as MySQL or SQLite
-   Add proper user authentication
-   Hash passwords instead of storing credentials directly in source
    code
-   Add input validation and error handling
-   Add estimated delivery notifications
-   Add search/filter functionality for admin
-   Add a graphical or web-based interface
-   Add laundry staff/washerman accounts
-   Add cancellation and order-history features
-   Generate downloadable digital receipts

## 📚 Learning Outcomes

This project demonstrates practical use of:

-   C++ programming
-   Object-Oriented Programming
-   Structures and enumerations
-   File input/output
-   STL containers
-   Maps and vectors
-   Date/time functions
-   Dynamic memory management
-   Menu-driven console applications
-   Basic system design

## 👨‍💻 Project

**Laundry Management System**

Built as a C++ console application for managing hostel laundry
operations.
