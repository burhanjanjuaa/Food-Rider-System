#include <iostream>
#include <string>
#include <cmath>

using namespace std;

const int MAX_ITEMS = 100;
const int MAX_USERS = 20;
const int MAX_CART = 50;
const int MAX_ORDERS = 20;

class User {
protected:
    string username, password, userType;
public:
    User(string u, string p, string t) {
        username = u;
        password = p;
        userType = t;
    }
    virtual ~User() {}
    string getUsername() { return username; }
    string getUserType() { return userType; }
    virtual bool login(string u, string p) {
        return username == u && password == p;
    }
    virtual void displayMenu() = 0;
};

class FoodItem {
    int id;
    string name, desc;
    double price;
public:
    FoodItem() {}
    FoodItem(int i, string n, double p, string d) {
        id = i;
        name = n;
        price = p;
        desc = d;
    }
    int getId() { return id; }
    string getName() { return name; }
    double getPrice() { return price; }
    void display() {
        cout << id << ". " << name << " - Rs." << price << "\n   " << desc << endl;
    }
};

class Order {
    static int nextId;
    int orderId;
    int custId;
    FoodItem items[MAX_CART];
    int qty[MAX_CART];
    int count;
    string status;
    double total;
public:
    Order() {}
    Order(int c) {
        custId = c;
        orderId = nextId;
        nextId++;
        count = 0;
        total = 0;
        status = "Pending";
    }
    void addItem(FoodItem f, int q) {
        items[count] = f;
        qty[count] = q;
        total += f.getPrice() * q;
        count++;
    }
    void displayOrder() {
        cout << "\nOrder ID: " << orderId << endl;
        cout << "Status: " << status << endl;
        for (int i = 0; i < count; i++) {
            cout << " - " << items[i].getName() << " x" << qty[i]
                << " = Rs." << items[i].getPrice() * qty[i] << endl;
        }
        cout << "Total: Rs." << total << endl;
    }
};
int Order::nextId = 1000;

class Customer : public User {
    int id;
    int cartId[MAX_CART], cartQty[MAX_CART];
    int cartSize;
    Order orders[MAX_ORDERS];
    int orderCount;
public:
    Customer(int i, string u, string p) : User(u, p, "Customer") {
        id = i;
        cartSize = 0;
        orderCount = 0;
    }

    void displayMenu() {
        cout << "\nCustomer Menu" << endl;
        cout << "1. View Menu" << endl;
        cout << "2. Add to Cart" << endl;
        cout << "3. View Cart" << endl;
        cout << "4. Place Order" << endl;
        cout << "5. View Orders" << endl;
        cout << "6. Logout" << endl;
    }

    void addToCart(int foodId, int qty) {
        for (int i = 0; i < cartSize; i++) {
            if (cartId[i] == foodId) {
                cartQty[i] += qty;
                return;
            }
        }
        cartId[cartSize] = foodId;
        cartQty[cartSize] = qty;
        cartSize++;
    }

    void viewCart(FoodItem menu[], int n) {
        if (cartSize == 0) {
            cout << "Cart is empty." << endl;
            return;
        }
        double total = 0;
        for (int i = 0; i < cartSize; i++) {
            for (int j = 0; j < n; j++) {
                if (menu[j].getId() == cartId[i]) {
                    menu[j].display();
                    total += menu[j].getPrice() * cartQty[i];
                }
            }
        }
        cout << "Total: Rs." << total << endl;
    }

    void placeOrder(FoodItem menu[], int n) {
        if (cartSize == 0) {
            cout << "Cart is empty." << endl;
            return;
        }
        Order o(id);
        for (int i = 0; i < cartSize; i++) {
            for (int j = 0; j < n; j++) {
                if (menu[j].getId() == cartId[i]) {
                    o.addItem(menu[j], cartQty[i]);
                }
            }
        }
        orders[orderCount] = o;
        orderCount++;
        cartSize = 0;
        cout << "Order placed successfully!" << endl;
        o.displayOrder();
    }

    void viewOrderHistory() {
        if (orderCount == 0) {
            cout << "No orders yet." << endl;
            return;
        }
        for (int i = 0; i < orderCount; i++) {
            orders[i].displayOrder();
            cout << "------------------" << endl;
        }
    }
};

class Restaurant : public User {
    int id;
    string name;
    FoodItem menu[MAX_ITEMS];
    int menuSize;
public:
    Restaurant(int i, string u, string p, string n) : User(u, p, "Restaurant") {
        id = i;
        name = n;
        menuSize = 0;
    }

    void displayMenu() {
        cout << "\nRestaurant Menu (" << name << ")" << endl;
        cout << "1. View Menu" << endl;
        cout << "2. Add Food Item" << endl;
        cout << "3. Logout" << endl;
    }

    void addFoodItem(int i, string n, double p, string d) {
        menu[menuSize] = FoodItem(i, n, p, d);
        menuSize++;
    }

    void displayRestaurantMenu() {
        if (menuSize == 0) {
            cout << "Menu is empty." << endl;
            return;
        }
        for (int i = 0; i < menuSize; i++) {
            menu[i].display();
        }
    }
};

class Rider : public User {
public:
    Rider(int id, string u, string p) : User(u, p, "Rider") {}
    void displayMenu() {
        cout << "\nRider Menu" << endl;
        cout << "1. View Assigned Orders" << endl;
        cout << "2. Logout" << endl;
    }
};

class Admin : public User {
public:
    Admin(string u, string p) : User(u, p, "Admin") {}
    void displayMenu() {
        cout << "\nAdmin Menu" << endl;
        cout << "1. View Reports (Coming soon)" << endl;
        cout << "2. Logout" << endl;
    }
};

class FoodDeliverySystem {
    User* users[MAX_USERS];
    int userCount;
    FoodItem menu[MAX_ITEMS];
    int menuCount;
    int nextId;
public:
    FoodDeliverySystem() {
        userCount = 0;
        menuCount = 0;
        nextId = 1;

        users[userCount++] = new Customer(1, "cust1", "123");
        users[userCount++] = new Restaurant(1, "rest1", "123", "Hot Meals");
        users[userCount++] = new Rider(1, "rider1", "123");
        users[userCount++] = new Admin("admin", "admin");

        menu[menuCount++] = FoodItem(nextId++, "Burger", 120, "Beef burger");
        menu[menuCount++] = FoodItem(nextId++, "Pizza", 250, "Large pizza");
    }

    ~FoodDeliverySystem() {
        for (int i = 0; i < userCount; i++) {
            delete users[i];
        }
    }

    void run() {
        while (true) {
            cout << "\n1. Login\n2. Exit\nChoice: ";
            int ch;
            cin >> ch;
            if (ch == 2) break;

            string u, p;
            cout << "Username: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;

            User* user = loginUser(u, p);
            if (!user) {
                cout << "Invalid login" << endl;
                continue;
            }

            cout << "Welcome " << user->getUsername() << "!" << endl;

            while (true) {
                user->displayMenu();
                int c;
                cin >> c;

                if (user->getUserType() == "Customer") {
                    Customer* cust = (Customer*)user;
                    if (c == 1) showMenu();
                    else if (c == 2) {
                        showMenu();
                        int id, q;
                        cout << "Enter food ID & qty: ";
                        cin >> id >> q;
                        cust->addToCart(id, q);
                    }
                    else if (c == 3) cust->viewCart(menu, menuCount);
                    else if (c == 4) cust->placeOrder(menu, menuCount);
                    else if (c == 5) cust->viewOrderHistory();
                    else if (c == 6) break;
                }

                else if (user->getUserType() == "Restaurant") {
                    Restaurant* rest = (Restaurant*)user;
                    if (c == 1) rest->displayRestaurantMenu();
                    else if (c == 2) {
                        string n, d;
                        double p;
                        cout << "Name: ";
                        cin >> ws;
                        getline(cin, n);
                        cout << "Price: ";
                        cin >> p;
                        cout << "Description: ";
                        cin >> ws;
                        getline(cin, d);
                        rest->addFoodItem(nextId, n, p, d);
                        menu[menuCount++] = FoodItem(nextId++, n, p, d);
                    }
                    else if (c == 3) break;
                }

                else if ((user->getUserType() == "Rider" || user->getUserType() == "Admin") && c == 2)
                    break;

                else
                    cout << "Invalid option." << endl;
            }
        }
    }

    User* loginUser(string u, string p) {
        for (int i = 0; i < userCount; i++) {
            if (users[i]->login(u, p)) return users[i];
        }
        return NULL;
    }

    void showMenu() {
        for (int i = 0; i < menuCount; i++) {
            menu[i].display();
        }
    }
};

int main() {
    FoodDeliverySystem sys;
    sys.run();
    return 0;
}