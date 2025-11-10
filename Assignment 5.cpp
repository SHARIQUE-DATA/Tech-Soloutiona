#include <iostream>
#include <cstring>   
using namespace std;

class Employee {
private:
    char* name;             // dynamic memory (to show deep copy)
    int id;
    double salary;

    static int employeeCount;            // shared among all objects
    static const string companyName;     // constant company name

public:
    //  Constructor (initializer list for id and salary)
    Employee(const char* n, int i, double s) : id(i), salary(s) {
        // Allocate memory and copy name 
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n); 
        employeeCount++;
    }

    //  Copy constructor (deep copy)
    Employee(const Employee& other) {
        id = other.id;
        salary = other.salary;

        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name); 
        employeeCount++;
    }

    //  Getter for name 
    const char* getName() const {
        return name;
    }

    //  Display function 
    void display() const {
        cout << "Company: " << companyName << "\n";
        cout << "Name   : " << name << "\n";
        cout << "ID     : " << id << "\n";
        cout << "Salary : $" << salary << "\n";
        cout << "-----------------------------\n";
    }

    //  Setter using 'this' pointer
    void setSalary(double salary) {
        this->salary = salary;
    }

    // Static function
    static void showTotalEmployees() {
        cout << "Total Employees: " << employeeCount << "\n";
    }

    //  Function returning an object
    static Employee giveBonus(const Employee& e) {
        Employee temp(e);    // deep copy made
        temp.salary += 5000; // add bonus
        return temp;
    }

    //  Destructor
    ~Employee() {
        delete[] name;
        employeeCount--;
    }
};

// Initialize static members
int Employee::employeeCount = 0;
const string Employee::companyName = "TechSolutions";

//  Function demonstrating object as argument
void showPerformance(const Employee& e) {
    cout << e.getName() << "'s performance: Excellent!\n";
}

int main() {
    cout << " TechSolutions Employee Management System \n\n";

    // 1st Dynamic allocation
    Employee* e1 = new Employee("Rafy", 101, 75000);
    e1->display();

    // 2nd Normal object
    Employee e2("Sharique", 103, 92000);
    e2.display();

    Employee::showTotalEmployees();

    cout << "\n--- Deep Copy Demonstration ---\n";

    // 3️rd Deep copy
    Employee e3 = *e1;
    cout << "Original:\n";
    e1->display();
    cout << "Copied (deep copy):\n";
    e3.display();

    // Modify original to show difference
    e1->setSalary(90000);
    cout << "\nAfter modifying original salary:\n";
    cout << "Original:\n";
    e1->display();
    cout << "Copied (unchanged):\n";
    e3.display();

    cout << "\n--- Returning Object From Function ---\n";
    Employee bonusEmp = Employee::giveBonus(e2);
    bonusEmp.display();

    cout << "\n--- Passing Object As Argument ---\n";
    showPerformance(e2);

    Employee::showTotalEmployees();

    delete e1; // Free dynamic memory

    cout << "\nProgram finished successfully.\n";
    return 0;
}

    