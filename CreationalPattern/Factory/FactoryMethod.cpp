#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Burger{
    public:
        virtual void prepare() = 0;
        virtual ~Burger(){}
};

class BasicBurger: public Burger{
    public:
        void prepare() override{
            cout << "Preparing Basic Burger" << endl;
        }
};

class StandardBurger: public Burger{
    public:
        void prepare() override{
            cout << "Preparing Standard Burger" << endl;
        }
};

class PremiumBurger: public Burger{
    public:
        void prepare() override{
            cout << "Preparing Premium Burger" << endl;
        }
};
class BasicWheatBurger: public BasicBurger{
    public:
        void prepare() override{
            cout << "Preparing Basic Wheat Burger" << endl;
        }
};

class StandardWheatBurger: public StandardBurger{
    public:
        void prepare() override{
            cout << "Preparing Standard Wheat Burger" << endl;
        }
};
class PremiumWheatBurger: public PremiumBurger{
    public:
        void prepare() override{
            cout << "Preparing Premium Wheat Burger" << endl;
        }
};
class Factory{
    public:
        virtual Burger* createBurger(string type) = 0;
};

class SinghBurgerFactory: public Factory{
    public:
        Burger* createBurger(string type) override{
            if(type == "Basic"){
                return new BasicBurger();
            }
            else if(type == "Standard"){
                return new StandardBurger();
            }
            else if(type == "Premium"){
                return new PremiumBurger();
            }
            else{
                return nullptr;
            }
        }
};

class WheatBurgerFactory: public Factory{
    public:
        Burger* createBurger(string type) override{
            if(type == "Basic"){
                return new BasicWheatBurger();
            }
            else if(type == "Standard"){
                return new StandardWheatBurger();
            }
            else if(type == "Premium"){
                return new PremiumWheatBurger();
            }
            else{
                return nullptr;
            }
        }
};
int main()
{
    string type="Standard";
    Factory* factory = new SinghBurgerFactory();
    Burger* burger = factory->createBurger(type);
    if(burger){
        burger->prepare();
        delete burger;
    }
    delete factory;
   return 0;
}
