

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

/* =========================================================
   BASE CLASS (ABSTRACTION)
   ========================================================= */
class BaseEntity {
public:
    virtual void input() = 0;
    virtual void display() = 0;
};

/* =========================================================
   EMPLOYEE CLASS
   ========================================================= */
class Employee : public BaseEntity {
private:
    int id;
    string name;
    string role;
    float salary;

public:
    void input() {
        cout << "\nEnter Employee ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Role: ";
        cin >> role;
        cout << "Enter Salary: ";
        cin >> salary;
    }

    void display() {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nRole: " << role
             << "\nSalary: " << salary << endl;
    }

    // Getter for searching
    int getID() {
        return id;
    }

    // Save to file
    void saveToFile(ofstream &file) {
        file << id << " " << name << " " << role << " " << salary << endl;
    }

    // Load from file
    void loadFromFile(ifstream &file) {
        file >> id >> name >> role >> salary;
    }
};

/* =========================================================
   PROJECT CLASS
   ========================================================= */
class Project : public BaseEntity {
private:
    int projectID;
    string name;
    string status;

public:
    void input() {
        cout << "\nEnter Project ID: ";
        cin >> projectID;
        cout << "Enter Project Name: ";
        cin >> name;
        cout << "Enter Status: ";
        cin >> status;
    }

    void display() {
        cout << "\nProject ID: " << projectID
             << "\nName: " << name
             << "\nStatus: " << status << endl;
    }

    // Getter for searching
    int getID() {
        return projectID;
    }

    void saveToFile(ofstream &file) {
        file << projectID << " " << name << " " << status << endl;
    }

    void loadFromFile(ifstream &file) {
        file >> projectID >> name >> status;
    }
};

/* =========================================================
   MATERIAL CLASS
   ========================================================= */
class Material {
private:
    string name;
    int quantity;

public:
    void input() {
        cout << "\nEnter Material Name: ";
        cin >> name;
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void display() {
        cout << "\nMaterial: " << name
             << "\nQuantity: " << quantity << endl;
    }

    void saveToFile(ofstream &file) {
        file << name << " " << quantity << endl;
    }

    void loadFromFile(ifstream &file) {
        file >> name >> quantity;
    }
};

/* =========================================================
   EXPENSE CLASS
   ========================================================= */
class Expense {
private:
    string type;
    float amount;

public:
    void input() {
        cout << "\nEnter Type: ";
        cin >> type;
        cout << "Enter Amount: ";
        cin >> amount;
    }

    void display() {
        cout << "\nType: " << type
             << "\nAmount: " << amount << endl;
    }

    void saveToFile(ofstream &file) {
        file << type << " " << amount << endl;
    }

    void loadFromFile(ifstream &file) {
        file >> type >> amount;
    }
};

/* =========================================================
   LOAD & SAVE FUNCTIONS
   ========================================================= */
void loadEmployees(vector<Employee> &employees) {
    ifstream file("employees.txt");

    while (true) {
        Employee e;

        // Try reading
        e.loadFromFile(file);

        // Stop if reading fails
        if (!file) break;

        employees.push_back(e);
    }

    file.close();
}

void saveEmployees(vector<Employee> &employees) {
    ofstream file("employees.txt");
    for (auto &e : employees) {
        e.saveToFile(file);
    }
    file.close();
}

void loadProjects(vector<Project> &projects) {
    ifstream file("projects.txt");

    while (true) {
        Project p;
        p.loadFromFile(file);

        if (!file) break;

        projects.push_back(p);
    }

    file.close();
}
void loadMaterials(vector<Material> &materials) {
    ifstream file("materials.txt");

    while (true) {
        Material m;
        m.loadFromFile(file);
        if (!file) break;
        materials.push_back(m);
    }

    file.close();
}

void saveMaterials(vector<Material> &materials) {
    ofstream file("materials.txt");

    for (auto &m : materials) {
        m.saveToFile(file);
    }

    file.close();
}

void loadExpenses(vector<Expense> &expenses) {
    ifstream file("expenses.txt");

    while (true) {
        Expense e;
        e.loadFromFile(file);
        if (!file) break;
        expenses.push_back(e);
    }

    file.close();
}

void saveExpenses(vector<Expense> &expenses) {
    ofstream file("expenses.txt");

    for (auto &e : expenses) {
        e.saveToFile(file);
    }

    file.close();
}

void saveProjects(vector<Project> &projects) {
    ofstream file("projects.txt");
    for (auto &p : projects) {
        p.saveToFile(file);
    }
    file.close();
}

/* =========================================================
   SEARCH FUNCTIONS
   ========================================================= */

// Search Employee by ID
void searchEmployeeByID(vector<Employee> &employees) {
    int id;
    cout << "\nEnter Employee ID: ";
    cin >> id;

    bool found = false;

    for (auto &e : employees) {
        if (e.getID() == id) {
            cout << "\nEmployee Found:\n";
            e.display();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nEmployee not found!\n";
    }
}

// Search Project by ID
void searchProjectByID(vector<Project> &projects) {
    int id;
    cout << "\nEnter Project ID: ";
    cin >> id;

    bool found = false;

    for (auto &p : projects) {
        if (p.getID() == id) {
            cout << "\nProject Found:\n";
            p.display();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nProject not found!\n";
    }
}

/* =========================================================
   MAIN FUNCTION
   ========================================================= */
int main() {

    vector<Employee> employees;
    vector<Project> projects;
    vector<Material> materials;
    vector<Expense> expenses;

    // Load data
    loadEmployees(employees);
    loadProjects(projects);
    loadMaterials(materials);
    loadExpenses(expenses);

    int choice;

    do {
        cout << "\n===== ENGINEERING MANAGEMENT SYSTEM =====\n";
        cout << "1. Employee\n2. Project\n3. Material\n4. Expense\n5. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
    cin.clear();               // reset error
    cin.ignore(1000, '\n');   // discard bad input
    cout << "Invalid input! Try again.\n";
    continue;
}

        /* ================= EMPLOYEE ================= */
        if (choice == 1) {
            int ch;
            cout << "\n1. Add\n2. View\n3. Search\nChoice: ";
            if (!(cin >> ch)) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input!\n";
    continue;
}

            if (ch == 1) {
                Employee e;
                e.input();
                employees.push_back(e);
                saveEmployees(employees);
            }
            else if (ch == 2) {
                for (auto &e : employees) e.display();
            }
            else if (ch == 3) {
                searchEmployeeByID(employees);
            }
        }

        /* ================= PROJECT ================= */
        else if (choice == 2) {
            int ch;
            cout << "\n1. Add\n2. View\n3. Search\nChoice: ";
            cin >> ch;

            if (ch == 1) {
                Project p;
                p.input();
                projects.push_back(p);
                saveProjects(projects);
            }
            else if (ch == 2) {
                for (auto &p : projects) p.display();
            }
            else if (ch == 3) {
                searchProjectByID(projects);
            }
        }

        /* ================= MATERIAL ================= */
        else if (choice == 3) {
            int ch;
            cout << "\n1. Add Material\n2. View Materials\nChoice: ";
            cin >> ch;

            if (ch == 1) {
                Material m;
                m.input();
                materials.push_back(m);
                saveMaterials(materials);
            }
            else if (ch == 2) {
                for (auto &m : materials) m.display();
            }
        }

        /* ================= EXPENSE ================= */
        else if (choice == 4) {
            int ch;
            cout << "\n1. Add Expense\n2. View Expenses\nChoice: ";
            cin >> ch;

            if (ch == 1) {
                Expense e;
                e.input();
                expenses.push_back(e);
                saveExpenses(expenses);
            }
            else if (ch == 2) {
                for (auto &e : expenses) e.display();
            }
        }

    } while (choice != 5);

    cout << "\nData saved. Exiting system...\n";
    return 0;
}
