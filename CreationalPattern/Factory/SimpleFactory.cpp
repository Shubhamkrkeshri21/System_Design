#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Burger {
public:
    virtual void prepare() = 0;
    virtual ~Burger() {}
};

class BasicBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Basic Burger" << endl;
    }
};

class StandardBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Standard Burger" << endl;
    }
};

class PremiumBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Premium Burger" << endl;
    }
};

class Factory {
public:
    Burger* createBurger(string type) {
        if (type == "Basic") {
            return new BasicBurger();
        }
        else if (type == "Standard") {
            return new StandardBurger();
        }
        else if (type == "Premium") {
            return new PremiumBurger();
        }
        else {
            return nullptr;
        }
    }
};

int main() {
    string type = "Basic";

    Factory factory;
    Burger* burger = factory.createBurger(type);

    if (burger) {
        burger->prepare();
        delete burger;
    }

    return 0;
}
