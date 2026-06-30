#include <iomanip>
#include<vector>
#include <jdbc/cppconn/statement.h>
#include <jdbc/mysql_driver.h>
#include <jdbc/mysql_connection.h>
#include <jdbc/cppconn/driver.h>
#include <jdbc/cppconn/exception.h>
#include <jdbc/cppconn/connection.h>
#include <jdbc/cppconn/prepared_statement.h>
#include <jdbc/cppconn/resultset.h>
using namespace std;
sql::Connection *con;

int current_customer_id = -1;
\
struct CartItem
{
    int food_id;
    string food_name;
    double price;
    int quantity;
};

vector<CartItem> cart;

// ================= CUSTOMER FUNCTIONS =================
void customer_registration()
{
    string name, email, password;

    cin.ignore();

    cout << "\n========== CUSTOMER REGISTRATION ==========\n";

    cout << "Enter Name: ";
    getline(cin, name);

    cout << "Enter Email: ";
    getline(cin, email);

    cout << "Enter Password: ";
    getline(cin, password);
    // Database insertion code will come here

    try
    {
        sql::PreparedStatement *pstmt;

        pstmt = con->prepareStatement(
            "INSERT INTO Customer(name,email,password) VALUES(?,?,?)"
        );

        pstmt->setString(1, name);
        pstmt->setString(2, email);
        pstmt->setString(3, password);

        pstmt->execute();

        cout << "\nCustomer Registered Successfully!\n";

        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError : " << e.what() << endl;
    }

    
}



void view_food_menu()
{
    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement("SELECT * FROM Food");

        res = pstmt->executeQuery();

        cout << "\n========================================================\n";
        cout << "                    FOOD MENU\n";
        cout << "========================================================\n";

        cout << left << setw(10) << "ID"
             << setw(25) << "Food Name"
             << setw(20) << "Category"
             << setw(10) << "Price" << endl;

        cout << "--------------------------------------------------------\n";

        while(res->next())
        {
            cout << left << setw(10) << res->getInt("food_id")
                 << setw(25) << res->getString("food_name")
                 << setw(20) << res->getString("category")
                 << setw(10) << res->getDouble("price")
                 << endl;
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void search_food()
{
    string food_name;

    cin.ignore();

    cout << "\nEnter Food Name: ";
    getline(cin, food_name);

    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT * FROM Food WHERE food_name LIKE ?"
        );

        pstmt->setString(1, "%" + food_name + "%");

        res = pstmt->executeQuery();

        bool found = false;

        cout << "\n========================================================\n";
        cout << "                  SEARCH RESULT\n";
        cout << "========================================================\n";

        cout << left << setw(10) << "ID"
             << setw(25) << "Food Name"
             << setw(20) << "Category"
             << setw(10) << "Price" << endl;

        cout << "--------------------------------------------------------\n";

        while(res->next())
        {
            found = true;

            cout << left << setw(10) << res->getInt("food_id")
                 << setw(25) << res->getString("food_name")
                 << setw(20) << res->getString("category")
                 << setw(10) << res->getDouble("price")
                 << endl;
        }

        if(!found)
        {
            cout << "\nFood Item Not Found!\n";
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void add_to_cart()
{
    int food_id, quantity;

    cout << "\nEnter Food ID: ";
    cin >> food_id;

    cout << "Enter Quantity: ";
    cin >> quantity;

    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT * FROM Food WHERE food_id=?"
        );

        pstmt->setInt(1, food_id);

        res = pstmt->executeQuery();

        if(res->next())
        {
            CartItem item;

            item.food_id = res->getInt("food_id");
            item.food_name = res->getString("food_name");
            item.price = res->getDouble("price");
            item.quantity = quantity;

            cart.push_back(item);

            cout << "\nItem Added To Cart Successfully!\n";
        }
        else
        {
            cout << "\nInvalid Food ID!\n";
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void view_cart()
{
    if(cart.empty())
    {
        cout << "\nCart is Empty!\n";
        return;
    }

    double total = 0;

    cout << "\n============================================================\n";
    cout << "                        YOUR CART\n";
    cout << "============================================================\n";

    cout << left << setw(10) << "ID"
         << setw(25) << "Food Name"
         << setw(10) << "Price"
         << setw(10) << "Qty"
         << setw(15) << "Amount" << endl;

    cout << "------------------------------------------------------------\n";

    for(int i = 0; i < cart.size(); i++)
    {
        double amount = cart[i].price * cart[i].quantity;
        total += amount;

        cout << left << setw(10) << cart[i].food_id
             << setw(25) << cart[i].food_name
             << setw(10) << cart[i].price
             << setw(10) << cart[i].quantity
             << setw(15) << amount
             << endl;
    }

    cout << "------------------------------------------------------------\n";
    cout << "Total Bill: Rs. " << total << endl;
}

void place_order()
{
    if(cart.empty())
    {
        cout << "\nCart is Empty!\n";
        return;
    }

    try
    {
        double total = 0;

        // Calculate total bill
        for(auto item : cart)
        {
            total += item.price * item.quantity;
        }

        // Insert into Orders table
        sql::PreparedStatement *pstmt;

        pstmt = con->prepareStatement(
            "INSERT INTO Orders(customer_id,total_amount) VALUES(?,?)"
        );

        pstmt->setInt(1, current_customer_id);
        pstmt->setDouble(2, total);

        pstmt->execute();

        delete pstmt;

        // Get the latest order_id
        sql::Statement *stmt = con->createStatement();

        sql::ResultSet *res =
            stmt->executeQuery("SELECT MAX(order_id) AS id FROM Orders");

        int order_id;

        if(res->next())
        {
            order_id = res->getInt("id");
        }

        delete res;
        delete stmt;

        // Insert all cart items into OrderDetails
        for(auto item : cart)
        {
            pstmt = con->prepareStatement(
                "INSERT INTO OrderDetails(order_id,food_id,quantity,subtotal) VALUES(?,?,?,?)"
            );

            pstmt->setInt(1, order_id);
            pstmt->setInt(2, item.food_id);
            pstmt->setInt(3, item.quantity);
            pstmt->setDouble(4, item.price * item.quantity);

            pstmt->execute();

            delete pstmt;
        }

        // nowClear cart after successful order
        cart.clear();

        cout << "\n=================================\n";
        cout << "Order Placed Successfully!\n";
        cout << "Order ID : " << order_id << endl;
        cout << "Total Amount : Rs. " << total << endl;
        cout << "=================================\n";
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError : " << e.what() << endl;
    }
}

void order_history()
{
    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT * FROM Orders WHERE customer_id = ?"
        );

        pstmt->setInt(1, current_customer_id);

        res = pstmt->executeQuery();

        bool found = false;

        cout << "\n============================================================\n";
        cout << "                     ORDER HISTORY\n";
        cout << "============================================================\n";

        cout << left << setw(10) << "Order ID"
             << setw(25) << "Order Date"
             << setw(15) << "Total Amount" << endl;

        cout << "------------------------------------------------------------\n";

        while(res->next())
        {
            found = true;

            cout << left << setw(10) << res->getInt("order_id")
                 << setw(25) << res->getString("order_date")
                 << setw(15) << res->getDouble("total_amount")
                 << endl;
        }

        if(!found)
        {
            cout << "\nNo Orders Found!\n";
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}


// ================= ADMIN FUNCTIONS =================



void add_food_item()
{
    string name, category;
    double price;

    cin.ignore();

    cout << "\n========== ADD FOOD ITEM ==========\n";

    cout << "Enter Food Name: ";
    getline(cin, name);

    cout << "Enter Category: ";
    getline(cin, category);

    cout << "Enter Price: ";
    cin >> price;

    try
    {
        sql::PreparedStatement *pstmt;

        pstmt = con->prepareStatement(
            "INSERT INTO Food(food_name, category, price) VALUES(?,?,?)"
        );

        pstmt->setString(1, name);
        pstmt->setString(2, category);
        pstmt->setDouble(3, price);

        pstmt->execute();

        cout << "\nFood Item Added Successfully!\n";

        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void view_food_items()
{
    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement("SELECT * FROM Food");

        res = pstmt->executeQuery();

        cout << "\n========================================================\n";
        cout << "                    FOOD ITEMS\n";
        cout << "========================================================\n";

        cout << left << setw(10) << "ID"
             << setw(25) << "Food Name"
             << setw(20) << "Category"
             << setw(10) << "Price" << endl;

        cout << "--------------------------------------------------------\n";

        bool found = false;

        while(res->next())
        {
            found = true;

            cout << left << setw(10) << res->getInt("food_id")
                 << setw(25) << res->getString("food_name")
                 << setw(20) << res->getString("category")
                 << setw(10) << res->getDouble("price")
                 << endl;
        }

        if(!found)
        {
            cout << "\nNo Food Items Available!\n";
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void update_food_item()
{
    int food_id;
    string food_name, category;
    double price;

    cout << "\n========== UPDATE FOOD ITEM ==========\n";

    cout << "Enter Food ID to Update: ";
    cin >> food_id;

    cin.ignore();

    cout << "Enter New Food Name: ";
    getline(cin, food_name);

    cout << "Enter New Category: ";
    getline(cin, category);

    cout << "Enter New Price: ";
    cin >> price;

    try
    {
        sql::PreparedStatement *pstmt;

        pstmt = con->prepareStatement(
            "UPDATE Food SET food_name=?, category=?, price=? WHERE food_id=?"
        );

        pstmt->setString(1, food_name);
        pstmt->setString(2, category);
        pstmt->setDouble(3, price);
        pstmt->setInt(4, food_id);

        int rows = pstmt->executeUpdate();

        if(rows > 0)
            cout << "\nFood Item Updated Successfully!\n";
        else
            cout << "\nFood ID Not Found!\n";

        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void delete_food_item()
{
    int food_id;

    cout << "\n========== DELETE FOOD ITEM ==========\n";

    cout << "Enter Food ID to Delete: ";
    cin >> food_id;

    try
    {
        sql::PreparedStatement *pstmt;

        pstmt = con->prepareStatement(
            "DELETE FROM Food WHERE food_id=?"
        );

        pstmt->setInt(1, food_id);

        int rows = pstmt->executeUpdate();

        if(rows > 0)
            cout << "\nFood Item Deleted Successfully!\n";
        else
            cout << "\nFood ID Not Found!\n";

        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}

void view_orders()
{
    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT o.order_id, c.name, o.order_date, o.total_amount "
            "FROM Orders o "
            "JOIN Customer c "
            "ON o.customer_id = c.customer_id"
        );

        res = pstmt->executeQuery();

        cout << "\n====================================================================\n";
        cout << "                           ALL ORDERS\n";
        cout << "====================================================================\n";

        cout << left
             << setw(10) << "Order ID"
             << setw(25) << "Customer Name"
             << setw(25) << "Order Date"
             << setw(15) << "Amount" << endl;

        cout << "--------------------------------------------------------------------\n";

        bool found = false;

        while(res->next())
        {
            found = true;

            cout << left
                 << setw(10) << res->getInt("order_id")
                 << setw(25) << res->getString("name")
                 << setw(25) << res->getString("order_date")
                 << setw(15) << res->getDouble("total_amount")
                 << endl;
        }

        if(!found)
        {
            cout << "\nNo Orders Found!\n";
        }

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << "\nError: " << e.what() << endl;
    }
}


void customer_Menu()
{
    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << " CUSTOMER DASHBOARD\n";
        cout << "=================================\n";

        cout << "1. View Food Menu\n";
        cout << "2. Search Food\n";
        cout << "3. Add To Cart\n";
        cout << "4. View Cart\n";
        cout << "5. Place Order\n";
        cout << "6. Order History\n";
        cout << "7. Logout\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                view_food_menu();
                break;

            case 2:
                search_food();
                break;

            case 3:
                add_to_cart();
                break;

            case 4:
                view_cart();
                break;

            case 5:
                place_order();
                break;

            case 6:
                order_history();
                break;

            case 7:
                cout << "\nLogging Out...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 7);
}

void admin_Menu()
{
    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << " ADMIN DASHBOARD\n";
        cout << "=================================\n";

        cout << "1. Add Food Item\n";
        cout << "2. View Food Items\n";
        cout << "3. Update Food Item\n";
        cout << "4. Delete Food Item\n";
        cout << "5. View Orders\n";
        cout << "6. Logout\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                add_food_item();
                break;

            case 2:
                view_food_items();
                break;

            case 3:
                update_food_item();
                break;

            case 4:
                delete_food_item();
                break;

            case 5:
                view_orders();
                break;

            case 6:
                cout << "\nLogging Out...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);
}







bool customer_login()
{
    string email, password;

    cin.ignore();

    cout << "\n========== CUSTOMER LOGIN ==========\n";

    cout << "Enter Email: ";
    getline(cin, email);

    cout << "Enter Password: ";
    getline(cin, password);

    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT * FROM Customer WHERE email=? AND password=?"
        );

        pstmt->setString(1, email);
        pstmt->setString(2, password);

        res = pstmt->executeQuery();

        if(res->next())
        {
            current_customer_id = res->getInt("customer_id");

            cout << "\nLogin Successful!\n";
            cout << "Welcome " << res->getString("name") << "!\n";

            delete res;
            delete pstmt;

            return true;
        }
        else
        {
            cout << "\nInvalid Email or Password!\n";

            delete res;
            delete pstmt;

            return false;
        }
    }
    catch(sql::SQLException &e)
    {
        cout << e.what() << endl;
        return false;
    }
}

bool admin_login()
{
    string username, password;

    cin.ignore();

    cout << "\n========== ADMIN LOGIN ==========\n";

    cout << "Enter Username: ";
    getline(cin, username);

    cout << "Enter Password: ";
    getline(cin, password);

    try
    {
        sql::PreparedStatement *pstmt;
        sql::ResultSet *res;

        pstmt = con->prepareStatement(
            "SELECT * FROM Admin WHERE username=? AND password=?"
        );

        pstmt->setString(1, username);
        pstmt->setString(2, password);

        res = pstmt->executeQuery();

        if(res->next())
        {
            cout << "\nAdmin Login Successful!\n";

            delete res;
            delete pstmt;

            return true;
        }

        cout << "\nInvalid Username or Password!\n";

        delete res;
        delete pstmt;
    }
    catch(sql::SQLException &e)
    {
        cout << e.what() << endl;
    }

    return false;
}


int main()
{
    try
{
    sql::mysql::MySQL_Driver *driver;

    driver = sql::mysql::get_mysql_driver_instance();

    con = driver->connect(
        "tcp://127.0.0.1:3306",
        "root",
        "YOUR_PASSWORD"
    );

    con->setSchema("onlinefoodorderingsystem");

    cout << "Database Connected Successfully!\n";
}
catch(sql::SQLException &e)
{
    cout << "Database Connection Failed!\n";
    cout << e.what() << endl;
    return 0;
}

    int choice;

    while(1)
    {
        cout << "\n=================================\n";
        cout << " ONLINE FOOD ORDERING SYSTEM\n";
        cout << "=================================\n";
        cout << "1. Customer Login\n";
        cout << "2. Customer Registration\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            if(customer_login())
            customer_Menu();
            break;

        case 2:
            customer_registration();
            break;

        case 3:
            if(admin_login())
            admin_Menu();
            break;

        case 4:
            cout << "\nThank You For Using The System.\n";
            return 0;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } 
}