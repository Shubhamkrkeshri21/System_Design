
#include <iostream>
#include <string>
using namespace std;

// Subsystem 1: Inventory
class Inventory {
public:
    bool checkStock(string product) {
        cout << "Checking stock for "
             << product << "..." << endl;

        return true;
    }
};

// Subsystem 2: Payment
class Payment {
public:
    bool processPayment(double amount) {
        cout << "Processing payment of Rs. "
             << amount << "..." << endl;

        return true;
    }
};

// Subsystem 3: Delivery
class Delivery {
public:
    void scheduleDelivery(string product) {
        cout << "Scheduling delivery for "
             << product << "..." << endl;
    }
};

// Subsystem 4: Email
class Email {
public:
    void sendConfirmation(string product) {
        cout << "Sending confirmation email for "
             << product << "..." << endl;
    }
};

// Facade
class OrderFacade {
private:
    Inventory inventory;
    Payment payment;
    Delivery delivery;
    Email email;

public:
    void placeOrder(string product, double amount) {

        cout << "\nStarting order process...\n" << endl;

        // Step 1: Check inventory
        if (!inventory.checkStock(product)) {
            cout << "Product is out of stock!" << endl;
            return;
        }

        // Step 2: Process payment
        if (!payment.processPayment(amount)) {
            cout << "Payment failed!" << endl;
            return;
        }

        // Step 3: Schedule delivery
        delivery.scheduleDelivery(product);

        // Step 4: Send confirmation
        email.sendConfirmation(product);

        cout << "\nOrder placed successfully!" << endl;
    }
};

// Client
int main() {

    OrderFacade orderFacade;

    orderFacade.placeOrder("Laptop", 55000);

    return 0;
}
