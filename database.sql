-- Create Database
CREATE DATABASE IF NOT EXISTS OnlineFoodOrderingSystem;

USE OnlineFoodOrderingSystem;

-- Customer Table
CREATE TABLE Customer(
    customer_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    email VARCHAR(100) UNIQUE NOT NULL,
    password VARCHAR(100) NOT NULL
);

--Default Admin
INSERT INTO Admin(username, password)
VALUES('admin', '1234');

-- Food Table
CREATE TABLE Food (
    food_id INT AUTO_INCREMENT PRIMARY KEY,
    food_name VARCHAR(100) NOT NULL,
    category VARCHAR(50) NOT NULL,
    price DECIMAL(10,2) NOT NULL
);

-- Orders Table
CREATE TABLE Orders (
    order_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT,
    order_date DATETIME DEFAULT CURRENT_TIMESTAMP,
    total_amount DECIMAL(10,2),

    FOREIGN KEY (customer_id)
    REFERENCES Customer(customer_id)
);

-- Order Details Table
CREATE TABLE OrderDetails (
    order_id INT,
    food_id INT,
    quantity INT NOT NULL,
    subtotal DECIMAL(10,2),

    PRIMARY KEY (order_id, food_id),

    FOREIGN KEY (order_id)
    REFERENCES Orders(order_id),

    FOREIGN KEY (food_id)
    REFERENCES Food(food_id)
);

-- Sample Food Items








