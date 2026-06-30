# 🍔 Online Food Ordering System

A console-based **Online Food Ordering System** developed in **C++** using **Object-Oriented Programming (OOP)** concepts and integrated with a **MySQL database** for persistent data storage.

This project allows customers to register, log in, browse food items, place orders, and view order history, while administrators can manage food items and monitor customer orders.

---

## 🚀 Features

### 👤 Customer Module

* Customer Registration
* Customer Login Authentication
* View Food Menu
* Search Food Items
* Add Items to Cart
* View Cart
* Place Orders
* View Order History

### 👨‍💼 Admin Module

* Admin Login Authentication
* Add New Food Items
* View Food Items
* Update Food Details
* Delete Food Items
* View All Customer Orders

---

## 🛠️ Technologies Used

* **Language:** C++
* **Database:** MySQL
* **Database Connectivity:** MySQL Connector/C++
* **Compiler:** MSVC (Microsoft Visual C++)
* **IDE:** Visual Studio Code
* **Concepts Used:**

  * Object-Oriented Programming (OOP)
  * File Handling
  * Exception Handling
  * STL (Vector, String, etc.)
  * Database Connectivity

---

## 📂 Database Schema

The project uses the following tables:

* Customer
* Admin
* Food
* Orders
* OrderDetails

The complete database creation script is available in:

```bash
database.sql
```

---

## ⚙️ Installation & Setup

### 1. Clone the Repository

```bash
git clone https://github.com/dheerajprajapat772/online-food-ordering-system.git
```

### 2. Open MySQL and Execute

```sql
SOURCE path_to_database.sql;
```

### 3. Install

* Visual Studio Community with Desktop Development with C++
* MySQL Server
* MySQL Connector/C++

### 4. Build the Project

Use MSVC Compiler:

```bash
cl /EHsc main.cpp ^
/I "C:\Program Files\MySQL\MySQL Connector C++ 9.7\include" ^
/link /LIBPATH:"C:\Program Files\MySQL\MySQL Connector C++ 9.7\lib64\vs14" mysqlcppconn.lib
```

### 5. Run the Application

```bash
.\main.exe
```

---

## 📸 Sample Functionalities

* Customer Registration
* Customer Login
* Food Management
* Cart Management
* Order Placement
* Order History
* Admin Dashboard

---

## 🎯 Learning Outcomes

Through this project, I gained hands-on experience in:

* Database Integration with C++
* MySQL Connector/C++ Usage
* SQL Query Handling
* Building Real-World Console Applications
* Implementing CRUD Operations
* Exception Handling
* OOP Design Principles

---

## 📸 Screenshots

### 🏠 Main Menu

![Main Menu](screenshots/main-menu.png)

---

### 👤 Customer Dashboard

![Customer Dashboard](screenshots/customer-dashboard.png)

---

### 🛒 Cart & Place Order

![Cart](screenshots/cart+order.png)

---

### 📜 Order History

![Order History](screenshots/order-history.png)

---

### 👨‍💼 Admin Dashboard

![Admin Dashboard](screenshots/admin-dashboard.png)

---

### 🗄️ MySQL Database

![SQL Query](screenshots/sql-query.png)

---

## 🔮 Future Enhancements

* Password Encryption
* Payment Gateway Integration
* Graphical User Interface (GUI)
* Online Delivery Tracking
* Discount & Coupon System
* User Profile Management

---

## 👨‍💻 Author

**Dheeraj Verma**

B.Tech Student | Sant Longowal Institute of Engineering and Technology (SLIET)

---

⭐ If you found this project useful, please consider giving it a star!
