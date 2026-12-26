#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Base Class
class User {
private:
    int userId;
    string name;
    string phoneNumber;

public:
    void setUserDetails(int id, string n, string phone) {
        userId = id;
        name = n;
        phoneNumber = phone;
    }

    void displayUserDetails() {
        cout << "\nCustomer ID: " << userId;
        cout << "\nName: " << name;
        cout << "\nPhone: " << phoneNumber << endl;
    }
};

// Derived Class
class Customer : public User {
private:
    string address;
    double walletBalance;

public:
    Customer(string addr) {
        address = addr;
        walletBalance = 0;
    }

    void addMoney(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        walletBalance += amount;
    }

    bool hasSufficientBalance(double amount) {
        return walletBalance >= amount && amount > 0;
    }

    void placeOrder(double amount) {
        walletBalance -= amount;
    }

    void displayCustomerDetails() {
        displayUserDetails();
        cout << "Address: " << address << endl;
        cout << "Wallet Balance: Rs. " << walletBalance << endl;
    }
};

// FoodOrder Class
class FoodOrder {
private:
    string foodName;
    double price;
    int quantity;

public:
    FoodOrder(string food, double p, int q) {
        foodName = food;
        price = p;
        quantity = q;
    }

    double calculateTotal() {
        return price * quantity;
    }

    void displayOrderDetails() {
        cout << foodName << "\t"
             << price << "\t"
             << quantity << "\t"
             << calculateTotal() << endl;
    }
};

// Payment Base Class
class Payment {
public:
    virtual bool makePayment(double amount) = 0;

    virtual ~Payment() {}
};

// UPI Payment
class UPIPayment : public Payment {
public:
    bool makePayment(double amount) override {
        cout << "\nUPI Payment Successful!";
        cout << "\nAmount Paid: Rs. " << amount << endl;
        return true;
    }
};

// Card Payment
class CardPayment : public Payment {
public:
    bool makePayment(double amount) override {
        cout << "\nCard Payment Successful!";
        cout << "\nAmount Paid: Rs. " << amount << endl;
        return true;
    }
};

// Cash Payment
class CashPayment : public Payment {
public:
    bool makePayment(double amount) override {
        cout << "\nCash Payment Successful!";
        cout << "\nAmount Paid: Rs. " << amount << endl;
        return true;
    }
};

// Main Function
int main() {

    Customer c1("Jaipur");

    c1.setUserDetails(101, "Veer", "9876543210");

    c1.addMoney(2000);

    vector<FoodOrder> cart;

    int choice, quantity;
    double totalBill = 0;

    // Food Menu
    while (true) {

        cout << "\n========== FOOD MENU ==========\n";
        cout << "1. Pizza       - Rs. 250\n";
        cout << "2. Burger      - Rs. 120\n";
        cout << "3. Coffee      - Rs. 80\n";
        cout << "4. Sandwich    - Rs. 100\n";
        cout << "5. French Fries- Rs. 90\n";
        cout << "6. Pasta       - Rs. 180\n";
        cout << "0. Checkout\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 0) {
            break;
        }

        string foodName;
        double price = 0;

        // Select Food
        switch (choice) {

            case 1:
                foodName = "Pizza";
                price = 250;
                break;

            case 2:
                foodName = "Burger";
                price = 120;
                break;

            case 3:
                foodName = "Coffee";
                price = 80;
                break;

            case 4:
                foodName = "Sandwich";
                price = 100;
                break;

            case 5:
                foodName = "French Fries";
                price = 90;
                break;

            case 6:
                foodName = "Pasta";
                price = 180;
                break;

            default:
                cout << "Invalid choice! Try again.\n";
                continue;
        }

        cout << "Enter quantity of " << foodName << ": ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Invalid quantity! Try again.\n";
            continue;
        }

        // Create Food Order
        FoodOrder order(foodName, price, quantity);

        cart.push_back(order);

        totalBill += order.calculateTotal();

        cout << foodName << " added to cart successfully!\n";

        cout << "Current Bill: Rs. " << totalBill << endl;
    }

    // Check Empty Cart
    if (cart.empty()) {
        cout << "\nYour cart is empty!\n";
        return 0;
    }

    // Display Final Bill
    cout << "\n========== YOUR BILL ==========\n";

    cout << "Food\t\tPrice\tQty\tTotal\n";

    for (FoodOrder order : cart) {
        order.displayOrderDetails();
    }

    cout << "\nTotal Bill: Rs. " << totalBill << endl;

    // Check Wallet Balance
    if (!c1.hasSufficientBalance(totalBill)) {
        cout << "\nInsufficient Wallet Balance!\n";
        cout << "Please add money before placing the order.\n";
        return 0;
    }

    // Payment Selection
    cout << "\n========== PAYMENT METHOD ==========\n";
    cout << "1. UPI Payment\n";
    cout << "2. Card Payment\n";
    cout << "3. Cash Payment\n";

    cout << "Select Payment Method: ";

    int paymentChoice;
    cin >> paymentChoice;

    UPIPayment upi;
    CardPayment card;
    CashPayment cash;

    Payment* payment = nullptr;

    switch (paymentChoice) {

        case 1:
            payment = &upi;
            break;

        case 2:
            payment = &card;
            break;

        case 3:
            payment = &cash;
            break;

        default:
            cout << "Invalid payment option!\n";
            return 0;
    }

    // Runtime Polymorphism
    bool status = payment->makePayment(totalBill);

    if (status) {

        c1.placeOrder(totalBill);

        cout << "\nOrder Placed Successfully!";
        cout << "\nYour food will be delivered soon.\n";

        cout << "\n========== CUSTOMER DETAILS ==========\n";

        c1.displayCustomerDetails();
    }

    return 0;
}