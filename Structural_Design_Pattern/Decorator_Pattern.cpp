#include <iostream>
#include <string>
#include <memory>
using namespace std;

// 1. Component
class Coffee {
public:
    virtual double cost() const = 0;
    virtual string description() const = 0;

    virtual ~Coffee() = default;
};

// 2. Concrete Component
class SimpleCoffee : public Coffee {
public:
    double cost() const override {
        return 50.0;
    }

    string description() const override {
        return "Simple Coffee";
    }
};

// 3. Base Decorator
class CoffeeDecorator : public Coffee {

protected:
    unique_ptr<Coffee> coffee;

public:
    CoffeeDecorator(unique_ptr<Coffee> coffee)
        : coffee(move(coffee)) {
    }
};

// 4. Milk Decorator
class MilkDecorator : public CoffeeDecorator {

public:
    MilkDecorator(unique_ptr<Coffee> coffee)
        : CoffeeDecorator(move(coffee)) {
    }

    double cost() const override {
        return coffee->cost() + 10.0;
    }

    string description() const override {
        return coffee->description() + ", Milk";
    }
};

// 5. Sugar Decorator
class SugarDecorator : public CoffeeDecorator {

public:
    SugarDecorator(unique_ptr<Coffee> coffee)
        : CoffeeDecorator(move(coffee)) {
    }

    double cost() const override {
        return coffee->cost() + 5.0;
    }

    string description() const override {
        return coffee->description() + ", Sugar";
    }
};

// 6. Chocolate Decorator
class ChocolateDecorator : public CoffeeDecorator {

public:
    ChocolateDecorator(unique_ptr<Coffee> coffee)
        : CoffeeDecorator(move(coffee)) {
    }

    double cost() const override {
        return coffee->cost() + 15.0;
    }

    string description() const override {
        return coffee->description() + ", Chocolate";
    }
};

// 7. Main
int main() {

    // Original coffee
    unique_ptr<Coffee> coffee =
        make_unique<SimpleCoffee>();

    // Add Milk
    coffee = make_unique<MilkDecorator>(
        move(coffee)
    );

    // Add Sugar
    coffee = make_unique<SugarDecorator>(
        move(coffee)
    );

    // Add Chocolate
    coffee = make_unique<ChocolateDecorator>(
        move(coffee)
    );

    cout << "Order: "
         << coffee->description() << endl;

    cout << "Total Price: Rs. "
         << coffee->cost() << endl;

    return 0;
}
