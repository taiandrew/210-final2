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


    return 0;
}