#include <iostream>
#include <memory>
#include <string>
using namespace std;

// 1. Subject Interface
class EmployeeInfo {
public:
    virtual void showDetails() = 0;
    virtual ~EmployeeInfo() = default;
};

// 2. Real Subject
class RealEmployeeInfo : public EmployeeInfo {
public:
    RealEmployeeInfo() {
        cout << "Loading employee database..." << endl;
    }

    void showDetails() override {
        cout << "Displaying confidential employee details."
             << endl;
    }
};

// 3. Proxy
class EmployeeInfoProxy : public EmployeeInfo {
private:
    unique_ptr<RealEmployeeInfo> realObject;
    string role;

public:
    EmployeeInfoProxy(string userRole)
        : role(userRole) {}

    void showDetails() override {

        // Access control
        if (role != "ADMIN") {
            cout << "Access Denied! Admin permission required."
                 << endl;
            return;
        }

        cout << "Access Granted!" << endl;

        // Lazy initialization
        if (!realObject) {
            realObject = make_unique<RealEmployeeInfo>();
        }

        // Forward request to Real Subject
        realObject->showDetails();
    }
};

// 4. Client
int main() {

    EmployeeInfo* employee1 =
        new EmployeeInfoProxy("USER");

    EmployeeInfo* employee2 =
        new EmployeeInfoProxy("ADMIN");

    cout << "\nUser trying to access:" << endl;
    employee1->showDetails();

    cout << "\nAdmin trying to access:" << endl;
    employee2->showDetails();

    delete employee1;
    delete employee2;

    return 0;
}
