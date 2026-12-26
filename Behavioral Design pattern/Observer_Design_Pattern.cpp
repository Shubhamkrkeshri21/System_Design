
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// Observer Interface
class Investor {
public:
    virtual void update(string stockName, double price) = 0;
    virtual ~Investor() = default;
};

// Concrete Observer 1
class EmailInvestor : public Investor {
private:
    string name;

public:
    EmailInvestor(string name) : name(name) {}

    void update(string stockName, double price) override {
        cout << "Email notification to " << name << ":\n";
        cout << stockName << " stock price is now "
             << price << "\n\n";
    }
};

// Concrete Observer 2
class MobileInvestor : public Investor {
private:
    string name;

public:
    MobileInvestor(string name) : name(name) {}

    void update(string stockName, double price) override {
        cout << "Mobile notification to " << name << ":\n";
        cout << stockName << " stock price is now "
             << price << "\n\n";
    }
};

// Subject Interface
class Subject {
public:
    virtual void subscribe(Investor* investor) = 0;
    virtual void unsubscribe(Investor* investor) = 0;
    virtual void notify() = 0;

    virtual ~Subject() = default;
};

// Concrete Subject
class Stock : public Subject {
private:
    string stockName;
    double price;
    vector<Investor*> investors;

public:
    Stock(string stockName, double price)
        : stockName(stockName), price(price) {}

    // Subscribe investor
    void subscribe(Investor* investor) override {

        auto it = find(
            investors.begin(),
            investors.end(),
            investor
        );

        if (it == investors.end()) {
            investors.push_back(investor);
            cout << "Investor subscribed successfully!\n";
        }
        else {
            cout << "Investor already subscribed!\n";
        }
    }

    // Unsubscribe investor
    void unsubscribe(Investor* investor) override {

        auto it = find(
            investors.begin(),
            investors.end(),
            investor
        );

        if (it != investors.end()) {
            investors.erase(it);
            cout << "Investor unsubscribed successfully!\n";
        }
    }

    // Notify all investors
    void notify() override {

        for (Investor* investor : investors) {
            investor->update(stockName, price);
        }
    }

    // Update stock price
    void setPrice(double newPrice) {

        if (price == newPrice) {
            cout << "Stock price is unchanged.\n";
            return;
        }

        price = newPrice;

        cout << "\n" << stockName
             << " stock price changed to "
             << price << "\n\n";

        notify();
    }
};

// Main Function
int main() {

    // Create Subject
    Stock tcs("TCS", 3400);

    // Create Observers
    EmailInvestor rahul("Rahul");
    MobileInvestor amit("Amit");
    EmailInvestor priya("Priya");

    // Subscribe investors
    tcs.subscribe(&rahul);
    tcs.subscribe(&amit);
    tcs.subscribe(&priya);

    // Try duplicate subscription
    tcs.subscribe(&rahul);

    // Change stock price
    tcs.setPrice(3500);

    // Unsubscribe Rahul
    cout << "\nRahul is unsubscribing...\n";
    tcs.unsubscribe(&rahul);

    // Change stock price again
    tcs.setPrice(3600);

    return 0;
}
