#include <iostream>
using namespace std;

// Base Class
class Employee {
protected:
    int empID;
    string name;

public:
    // Constructor
    Employee(int id, string n) {
        empID = id;
        name = n;
    }

    // Virtual Function
    virtual float calculateSalary() = 0;

    // Display Function
    virtual void display() {
        cout << "Employee ID: " << empID << endl;
        cout << "Name: " << name << endl;
    }

    // Virtual Destructor
    virtual ~Employee() {}
};

// Derived Class - Full Time Employee
class FullTimeEmployee : public Employee {
private:
    float basicPay, allowances, deductions;

public:
    FullTimeEmployee(int id, string n, float bp, float a, float d)
        : Employee(id, n) {

        // Constructor validation (kept as safety)
        if (bp < 0 || a < 0 || d < 0)
            throw "Invalid salary values entered!";

        basicPay = bp;
        allowances = a;
        deductions = d;
    }

    float calculateSalary() override {
        return basicPay + allowances - deductions;
    }
};

// Derived Class - Part Time Employee
class PartTimeEmployee : public Employee {
private:
    float hourlyRate, hoursWorked;

public:
    PartTimeEmployee(int id, string n, float hr, float hw)
        : Employee(id, n) {

        // Constructor validation (kept as safety)
        if (hr < 0 || hw < 0)
            throw "Invalid hourly rate or hours worked!";

        hourlyRate = hr;
        hoursWorked = hw;
    }

    float calculateSalary() override {
        return hourlyRate * hoursWorked;
    }
};

// Main Function
int main() {
    int choice;
    int id;
    string name;

    try {
        cout << "Select Employee Type:\n";
        cout << "1. Full Time Employee\n";
        cout << "2. Part Time Employee\n";
        cout << "Enter choice: ";
        cin >> choice;

        cout << "\nEnter Employee ID: ";
        cin >> id;

        cout << "Enter Employee Name: ";
        cin >> name;

        Employee* emp;

        if (choice == 1) {
            float bp, a, d;

            cout << "Enter Basic Pay: ";
            cin >> bp;

            // Immediate validation for basic pay
            if (bp < 0)
                throw "Basic Pay cannot be negative";

            cout << "Enter Allowances: ";
            cin >> a;

            // Immediate validation for allowances
            if (a < 0)
                throw "Allowances cannot be negative";

            cout << "Enter Deductions: ";
            cin >> d;

            // Immediate validation for deductions
            if (d < 0)
                throw "Deductions cannot be negative";

            // Object creation only if all inputs are valid
            emp = new FullTimeEmployee(id, name, bp, a, d);
        }
        else if (choice == 2) {
            float hr, hw;

            cout << "Enter Hourly Rate: ";
            cin >> hr;

            // Immediate validation for hourly rate
            if (hr < 0)
                throw "Hourly Rate cannot be negative";

            cout << "Enter Hours Worked: ";
            cin >> hw;

            // Immediate validation for hours worked
            if (hw < 0)
                throw "Hours Worked cannot be negative";

            // Object creation only if all inputs are valid
            emp = new PartTimeEmployee(id, name, hr, hw);
        }
        else {
            throw "Invalid employee type selected!";
        }

        cout << "\n--- Employee Details ---\n";
        emp->display();

        cout << "Calculated Salary: " << emp->calculateSalary() << endl;

        delete emp;
    }
    catch (const char* msg) {
        // Displays exact error message and terminates program
        cout << "\nException: " << msg << endl;
    }

    return 0;
}
