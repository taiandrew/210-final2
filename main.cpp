// COMSC 210 | Final 2 | 9 DEC 2025
// IDE: VS Code

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct CustomerNode {
    string name;
    string order;
    CustomerNode* next;
};

