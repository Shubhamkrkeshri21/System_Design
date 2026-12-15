
#include <iostream>
using namespace std;

// 1. Target Interface
class PaymentProcessor {
public:
    virtual void pay(double amount) = 0;
    virtual ~PaymentProcessor() = default;
};

// 2. Adaptee: Existing incompatible class
class OldPaymentGateway {
public:
    void makePayment(double amount) {
        cout << "Payment of Rs. " << amount
             << " made using Old Payment Gateway"
             << endl;
    }
};

// 3. Adapter
class OldPaymentAdapter : public PaymentProcessor {
private:
    OldPaymentGateway oldGateway;

public:
    void pay(double amount) override {
        oldGateway.makePayment(amount);
    }
};

// 4. Client
int main() {

    PaymentProcessor* processor =
        new OldPaymentAdapter();

    processor->pay(500);

    delete processor;

    return 0;
}

