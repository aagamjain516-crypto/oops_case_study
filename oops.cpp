#include <iostream>
#include <memory>
#include <stdexcept>

using namespace std;

// Base Class
class Employee {
protected:
  int empID;
  string name;

public:
  // Constructor
  Employee(int id, string n) : empID(id), name(n) {}

  // Pure Virtual Function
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
    if (bp < 0 || a < 0 || d < 0)
      throw runtime_error(
          "Invalid salary values: all fields must be non-negative.");
    basicPay = bp;
    allowances = a;
    deductions = d;
  }

  float calculateSalary() override {
    return basicPay + allowances - deductions;
  }

  void display() override {
    Employee::display();
    cout << "Type: Full Time Employee" << endl;
    cout << "Basic Pay: " << basicPay << endl;
    cout << "Allowances: " << allowances << endl;
    cout << "Deductions: " << deductions << endl;
  }
};

// Derived Class - Part Time Employee
class PartTimeEmployee : public Employee {
private:
  float hourlyRate, hoursWorked;

public:
  PartTimeEmployee(int id, string n, float hr, float hw) : Employee(id, n) {
    if (hr < 0 || hw < 0)
      throw runtime_error(
          "Invalid values: hourly rate and hours worked must be non-negative.");
    hourlyRate = hr;
    hoursWorked = hw;
  }

  float calculateSalary() override { return hourlyRate * hoursWorked; }

  void display() override {
    Employee::display();
    cout << "Type: Part Time Employee" << endl;
    cout << "Hourly Rate: " << hourlyRate << endl;
    cout << "Hours Worked: " << hoursWorked << endl;
  }
};

// Helper: get a non-negative float from the user with retry
float getNonNegativeFloat(const string &prompt) {
  float value;
  while (true) {
    cout << prompt;
    if (cin >> value) {
      if (value >= 0)
        return value;
      cout << "Error: Value cannot be negative. Please try again.\n";
    } else {
      cout << "Error: Invalid input. Please enter a numeric value.\n";
      cin.clear();
      cin.ignore(1000, '\n');
    }
  }
}

// Helper: get a valid employee type choice with retry
int getEmployeeChoice() {
  int choice;
  while (true) {
    cout << "\nSelect Employee Type:\n";
    cout << "1. Full Time Employee\n";
    cout << "2. Part Time Employee\n";
    cout << "Enter choice: ";
    if (cin >> choice && (choice == 1 || choice == 2))
      return choice;
    cout << "Error: Please enter 1 or 2.\n";
    cin.clear();
    cin.ignore(1000, '\n');
  }
}

int main() {
  try {
    int choice = getEmployeeChoice();

    int id;
    string name;

    cout << "\nEnter Employee ID: ";
    cin >> id;
    cout << "Enter Employee Name: ";
    cin >> name;

    unique_ptr<Employee> emp;

    if (choice == 1) {
      float bp = getNonNegativeFloat("Enter Basic Pay: ");
      float a = getNonNegativeFloat("Enter Allowances: ");
      float d = getNonNegativeFloat("Enter Deductions: ");
      emp = make_unique<FullTimeEmployee>(id, name, bp, a, d);
    } else {
      float hr = getNonNegativeFloat("Enter Hourly Rate: ");
      float hw = getNonNegativeFloat("Enter Hours Worked: ");
      emp = make_unique<PartTimeEmployee>(id, name, hr, hw);
    }

    cout << "\n--- Employee Details ---\n";
    emp->display();
    cout << "Calculated Salary: " << emp->calculateSalary() << endl;

  } catch (const runtime_error &e) {
    cout << "\nError: " << e.what() << endl;
  } catch (const exception &e) {
    cout << "\nUnexpected error: " << e.what() << endl;
  }

  return 0;
}
