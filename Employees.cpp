#include <iostream> //To use streams
#include <string> //To enable data type
#include <vector> //To store pointers for the objects
#include <exception> //To manange errors
#include <limits> //To clear input buffer

//===============================
// ERROR MANAGEMENT: EXCEPTIONS |
//===============================

class ErrorValidation : public std::exception {
private:
    std::string message;
public:
    ErrorValidation(const std::string& msg) : message(msg) {} //Custom error message
    const char* what() const noexcept override { //cutomizing the error report
        return message.c_str();
    }
};

//==================================
// ABSTRACT (BASE) CLASS: EMPLOYEE |
//==================================

class Employee {
    protected: //Intentional decision to simply display method
    //ATTRIBUTES
    std::string name;
    int id;

    public:
    //CONSTRUCTOR
    Employee(const std::string& _name, int _id): name (_name), id (_id) {
        //Empty body: the values were initialized in the member list
    }

    //VIRTUAL METHODS (NO IMPLEMENTATION LOGIC HERE)
    virtual double calculateSalary() const = 0;
    virtual std::string getEmployeeType() const = 0;


    virtual void displayEmployeeDetails() const {
        std::cout << "\n | ID: " << id  << std::endl;
        std::cout << " | Name: " << name << std::endl;
    }

    //DESTRUCTOR (RESOURCE MANAGEMENT FOR DERIVED CLASSES)
    virtual ~Employee() = default; //Good practice to prevent memory leaks
};

//==================================
// DERIVED CLASSES: EMPLOYEE TYPES |
//==================================

//CONTRACT EMPLOYEE CLASS

class ContractEmployee: public Employee {
    private:
    double monthlySalary;
    
    public:
    //Constructor 
    ContractEmployee(const std::string& _name, int _id, double _salary) //All parameters
        : Employee(_name, _id) { //Delegate to the base constructor
            setMonthlySalary(_salary); //Call to setter for validation
    } 
    //Set monthly salary method
    void setMonthlySalary(double _monthlySalary) {
        if (_monthlySalary <= 0) 
            throw ErrorValidation("Error: Salary must be greater than 0.");
        monthlySalary = _monthlySalary;
    }
    //Method to calculate salary: Overrides base class's
    double calculateSalary() const override{ 
        return monthlySalary; //No further calculations needed
    }
    //Method to get employee type 
    std::string getEmployeeType() const override{
        return "The employee is a contract employee and receives a salary.";
    }
    //Display details of employee
    void displayEmployeeDetails() const override {
        Employee::displayEmployeeDetails(); // Uses the base class code first
        std::cout << " | Type: Contract" << std::endl;
    }
};

//PROYECT-BASED EMPLOYEE CLASS 

class ProjectEmployee: public Employee {
    private:
    double hourlyRate;
    int workedHours;

    public:
    //Constructor 
    ProjectEmployee(const std::string& _name, int _id, double _hourlyRate, int _workedHours) 
    : Employee(_name, _id), hourlyRate(_hourlyRate) { 
        setWorkedHours(_workedHours); // Call to setter for validation
}
    //Set hourly rate
    void setHourlyRate(double _hourlyRate){
        hourlyRate = _hourlyRate;
    }
    //Set worked hours 
    void setWorkedHours(int _workedHours){
        if (_workedHours <=0 || _workedHours > 160) //Parameter limitations
         throw ErrorValidation("Error: The worked hours must be between 0 and 160.");
        workedHours = _workedHours;
    }
    //Method for salary: Overrides base class's
    double calculateSalary() const override{ 
        return hourlyRate * workedHours; //No further calculations needed
    }
    //Method to get employee type 
    std::string getEmployeeType() const override{
        return "The employee is a proyect-based employee and earns an hourly rate of " + std::to_string(hourlyRate) + ".";
    }
    //Display details of employee
    void displayEmployeeDetails() const override {
        Employee::displayEmployeeDetails(); // Uses the base class code first
        std::cout << " | Type: Project-based" << std::endl;
    }
};

//===========================
// ENUM CLASS: MENU OPTIONS |
//===========================

enum class MenuOption { AddContract = 1, AddProject, DisplayAll, Exit };

//===================================
// STATIC METHOD: DISPLAY EMPLOYEES |
//===================================

void displayAllEmployees(const std::vector<Employee*>& employees) {
    if (employees.empty()) {
        std::cout << "\n--- The list is empty. ---" << std::endl;
        return;
    }
    std::cout << "\n----- LIST OF EMPLOYEES -----" << std::endl;
    for (const auto& emp : employees) {
        emp->displayEmployeeDetails();
        std::cout << " | Calculated Salary: " << emp->calculateSalary() << std::endl;
        std::cout << "------------------------------" << std::endl;
    }
}

//=========================
// MAIN CLASS: CONTROLLER |
//=========================

int main() {
    std::vector<Employee*> employees;
    int input;
    bool running = true;

    while (running) {
        std::cout << "\n--- EMPLOYEE MANAGEMENT SYSTEM ---\n";
        std::cout << "1. Add Contract Employee\n2. Add Project Employee\n3. Display All\n4. Exit\nChoice: ";
        
        // Input validation for menu selection
        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }

        // Cast the integer input to our MenuOption enum
        MenuOption choice = static_cast<MenuOption>(input);

        switch (choice) {
            case MenuOption::AddContract: {
                std::string name;
                int id;
                double salary;

                std::cout << "Enter Name: ";
                std::cin.ignore(); 
                std::getline(std::cin, name);
                std::cout << "Enter ID: ";
                std::cin >> id;
                std::cout << "Enter Monthly Salary: ";
                std::cin >> salary;

                try {
                    employees.push_back(new ContractEmployee(name, id, salary));
                    std::cout << "\nContract Employee added successfully!" << std::endl;
                } catch (const ErrorValidation& e) {
                    std::cerr << ">>> Error: " << e.what() << std::endl;
                }
                break;
            }
            case MenuOption::AddProject: {
                std::string name;
                int id;
                double rate;
                int hours;

                std::cout << "Enter Name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Enter ID: ";
                std::cin >> id;
                std::cout << "Enter Hourly Rate: ";
                std::cin >> rate;
                std::cout << "Enter Worked Hours: ";
                std::cin >> hours;

                try {
                    employees.push_back(new ProjectEmployee(name, id, rate, hours));
                    std::cout << "\nProject Employee added successfully!" << std::endl;
                } catch (const ErrorValidation& e) {
                    std::cerr << ">>> Error: " << e.what() << std::endl;
                }
                break;
            }
            case MenuOption::DisplayAll:
                displayAllEmployees(employees);
                break;
            case MenuOption::Exit:
                running = false;
                break;
            default:
                std::cout << "Invalid choice, please try again." << std::endl;
        }
    }

    // Cleanup: Properly delete objects from the heap
    for (auto& emp : employees) {
        delete emp;
    }
    employees.clear();

    return 0;
}