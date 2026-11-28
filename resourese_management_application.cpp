

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <limits>
using namespace std;

// Base class - Reusability
class Resource {
protected:
    int id; string name; double unitCost; int quantity;
public:
    Resource(int id, string name, double cost, int qty)
        : id(id), name(name), unitCost(cost), quantity(qty) {}
    virtual ~Resource() {}
    virtual string getType() const = 0;
    virtual double calculateCost() const { return unitCost * quantity; }
    virtual void display() const {
        cout << left << setw(8) << id << setw(15) << getType()
             << setw(24) << name << setw(10) << quantity
             << fixed << setprecision(2) << calculateCost() << "\n";
    }
    string getName() const { return name; }
    double getUnitCost() const { return unitCost; }
    int getQuantity() const { return quantity; }
};

// Derived classes - Inheritance
class Material : public Resource {
public:
    Material(int id, string n, double c, int q) : Resource(id, n, c, q) {}
    string getType() const override { return "Material"; }
};
class Equipment : public Resource {
public:
    Equipment(int id, string n, double c, int q) : Resource(id, n, c, q) {}
    string getType() const override { return "Equipment"; }
};
class Labour : public Resource {
public:
    Labour(int id, string n, double c, int q) : Resource(id, n, c, q) {}
    string getType() const override { return "Labour"; }
};

// Factory - Centralized creation
class ResourceFactory {
public:
    static unique_ptr<Resource> createResource(string type, int id, string name, double rate, int qty) {
        transform(type.begin(), type.end(), type.begin(), ::tolower);
        // FIX: use unique_ptr(new ...) NOT make_unique (old Dev-C++ error)
        if (type == "material")  return unique_ptr<Resource>(new Material(id, name, rate, qty));
        if (type == "equipment") return unique_ptr<Resource>(new Equipment(id, name, rate, qty));
        if (type == "labour")    return unique_ptr<Resource>(new Labour(id, name, rate, qty));
        throw invalid_argument("Unknown type. Use material / equipment / labour.");
    }
};

// Project - Stores, calculates, displays, saves
class Project {
    int pid; string pname; vector<unique_ptr<Resource>> list;
public:
    Project(int id, string n) : pid(id), pname(n) {}
    void add(unique_ptr<Resource> r) { list.push_back(move(r)); }
    double total() const {
        double t = 0;
        for (auto &r : list) t += r->calculateCost();
        return t;
    }
    void display() const {
        cout << "\nProject: " << pname << " (ID: " << pid << ")\n";
        cout << left << setw(8) << "ID" << setw(15) << "Type" << setw(24) << "Resource" << setw(10) << "Qty" << "Cost\n";
        cout << string(75, '-') << "\n";
        for (auto &r : list) r->display();
        cout << string(75, '-') << "\nTotal estimated cost: Rs. " << fixed << setprecision(2) << total() << "\n";
    }
    void save() const {
        ofstream f("resources.txt");
        if (!f) throw runtime_error("Cannot open resources.txt");
        f << "Project ID: " << pid << "\nProject Name: " << pname << "\n";
        f << "Type,Name,Unit Cost,Quantity,Total Cost\n";
        for (auto &r : list)
            f << r->getType() << "," << r->getName() << "," << r->getUnitCost() << "," << r->getQuantity() << "," << r->calculateCost() << "\n";
        f << "Total Estimated Cost," << total() << "\n";
    }
};

// Validation helpers - Refactoring
int readInt(string p) { int v; while (true) { cout << p; if (cin >> v && v > 0) return v; cout << "Enter positive number.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); } }
double readDouble(string p) { double v; while (true) { cout << p; if (cin >> v && v >= 0) return v; cout << "Enter non-negative amount.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); } }

int main() {
    try {
        cout << "CONSTRUCTION PROJECT RESOURCE MANAGEMENT\n";
        int pid = readInt("Enter project ID: ");
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string pname; cout << "Enter project name: "; getline(cin, pname);
        Project p(pid, pname);
        int n = readInt("Number of resources to add: ");
        for (int i = 0; i < n; i++) {
            cout << "\nResource " << i + 1 << " (material / equipment / labour)\n";
            string type, name; cout << "Enter type: "; cin >> type;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter resource name: "; getline(cin, name);
            double rate = readDouble("Enter unit cost / rate (Rs.): ");
            int qty = readInt("Enter quantity / days: ");
            p.add(ResourceFactory::createResource(type, i + 1, name, rate, qty));
        }
        p.display();
        char ch; cout << "\nSave report to resources.txt? (y/n): "; cin >> ch;
        if (ch == 'y' || ch == 'Y') { p.save(); cout << "Report saved successfully.\n"; }
    } catch (const exception &e) { cerr << "Error: " << e.what() << "\n"; return 1; }
    return 0;
}