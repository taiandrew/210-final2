// COMSC 210 | Final 2 | 9 DEC 2025
// IDE: VS Code

#include <iostream>
#include <fstream>
#include <string>
#include <array>

using namespace std;

// Constants
string FILENAME = "/Users/andrewtai/Desktop/COMSC_210/210-final2/customers.txt";
int MAX_CUSTOMERS = 100;

// Structs
struct Customer {
    string name;
    string order;
};

struct CustomerNode {
    string name;
    string order;
    CustomerNode* next;
};

int main() {

    // Read file into array of Customers
    array<Customer, 100> customers;
    ifstream inFile(FILENAME);
    if (!inFile) {
        cerr << "Error opening file." << endl;
        return 1;
    }
    int customerCount = 0;
    string name, order;
    while (customerCount < MAX_CUSTOMERS && inFile >> name >> order) {
        customers[customerCount] = Customer{name, order};
        customerCount++;
    }
    inFile.close();

    return 0;
}