// COMSC 210 | Final 2 | 9 DEC 2025
// IDE: VS Code

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <deque>
#include <vector>
#include <list>

using namespace std;

// Constants
const string FILENAME_1 = "/Users/andrewtai/Desktop/COMSC_210/210-final2/customers1.txt";
const string FILENAME_2 = "/Users/andrewtai/Desktop/COMSC_210/210-final2/customers2.txt";
const string FILENAME_3 = "/Users/andrewtai/Desktop/COMSC_210/210-final2/customers3.txt";
const string FILENAME_4 = "/Users/andrewtai/Desktop/COMSC_210/210-final2/customers4.txt";
const int MAX_CUSTOMERS = 100;
const int N_PERIODS = 10;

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

// -----------------------
// Function prototypes
// -----------------------
// Reading data
int read_customer_data(const string& filename, array<Customer, MAX_CUSTOMERS>& customers);
void print_customer_array(const array<Customer, MAX_CUSTOMERS>& customers, int count);

// SLL / booth1
void add_node_sll(CustomerNode*& head, const string& name, const string& order);
void add_customer_sll(CustomerNode*& head, const array<Customer, MAX_CUSTOMERS>& customers);
void remove_head_sll(CustomerNode*& head);
void serve_customer_sll(CustomerNode*& head);
void print_sll(const CustomerNode* head);

int prob();

// Deque / booth2
void add_customer_deque(deque<Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers);
void serve_customer_deque(deque<Customer>& booth);

// Vector / booth3
void add_customer_vector(vector<Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers);
int serve_customer_vector(vector<Customer>& booth, int idx);

// List / booth4
void add_customer_list(list<Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers);
void serve_customer_list(list<Customer>& booth);

// -----------------------
// Main
// -----------------------
int main() {

    // Random seed
    srand(static_cast<unsigned int>(time(0)));

    // Read file into array of Customers
    array<Customer, MAX_CUSTOMERS> customers1;
    read_customer_data(FILENAME_1, customers1);

    array<Customer, MAX_CUSTOMERS> customers2;
    read_customer_data(FILENAME_2, customers2);

    array<Customer, MAX_CUSTOMERS> customers3;
    read_customer_data(FILENAME_3, customers3);

    array<Customer, MAX_CUSTOMERS> customers4;
    read_customer_data(FILENAME_4, customers4);

    // Simulation of booths : booth1: SLL; booth2: deque
    CustomerNode* booth1Head = nullptr;
    deque <Customer> booth2;
    vector <Customer> booth3;
    int idx = 0; // To keep track of vector front of line
    list <Customer> booth4;

    // Initial 3 customers
    cout << "Time period 0:" << endl;
    cout << " Booth 1" << endl;
    for (int i = 0; i < 3; i++) {
        add_customer_sll(booth1Head, customers1);
    }
    cout << " Booth 2" << endl;
    for (int i = 0; i < 3; i++) {
        add_customer_deque(booth2, customers2);
    }
    cout << " Booth 3" << endl;
    for (int i = 0; i < 3; i++) {
        add_customer_vector(booth3, customers3);
    }
    cout << " Booth 4" << endl;
    for (int i = 0; i < 3; i++) {
        add_customer_list(booth4, customers4);
    }

    // Time periods
    for (int t = 0; t < N_PERIODS; t++) {
        cout << "Time period " << t + 1 << ":" << endl;

        cout << " Booth 1" << endl;
        serve_customer_sll(booth1Head);
        if (prob() <= 50) {
            add_customer_sll(booth1Head, customers1);
        }

        cout << " Booth 2" << endl;
        serve_customer_deque(booth2);
        if (prob() <= 50) {
            add_customer_deque(booth2, customers2);
        }

        cout << " Booth 3" << endl;
        idx = serve_customer_vector(booth3, idx);
        if (prob() <= 50) {
            add_customer_vector(booth3, customers3);
        }

        cout << " Booth 4" << endl;
        serve_customer_list(booth4);
        if (prob() <= 50) {
            add_customer_list(booth4, customers4);
        }

    }

    return 0;
}

// -----------------------
// Programmer functions
// -----------------------
int read_customer_data(const string& filename, array<Customer, MAX_CUSTOMERS>& customers) {
    // Reads customer data from a file into an array of Customer structs

    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error opening file." << endl;
        return 1;
    }
    int count = 0;
    string name, order;
    while (count < MAX_CUSTOMERS && inFile >> name >> order) {
        customers[count] = Customer{name, order};
        count++;
    }
    inFile.close();
    return 1;
}

void print_customer_array(const array<Customer, MAX_CUSTOMERS>& customers, int count) {
    // Prints an array of customer objects; mostly for testing

    for (int i = 0; i < count; i++) {
        cout << customers[i].name << " " << customers[i].order << endl;
    }
}

void add_node_sll(CustomerNode*& head, const string& name, const string& order) {
    // Adds a customer to the end of the singly linked list

    CustomerNode* newNode = new CustomerNode{name, order, nullptr};
    if (!head) {
        head = newNode;
    } else {
        CustomerNode* tmp = head;
        while (tmp->next) {
            tmp = tmp->next;
        }
        tmp->next = newNode;
    }
}

void add_customer_sll(CustomerNode*& head, const array<Customer, MAX_CUSTOMERS>& customers) {
    // Adds a customer to the singly linked list by calling add_node_sll on a random entry in the customers array

    int index = rand() % MAX_CUSTOMERS;
    const Customer& customer = customers[index];

    add_node_sll(head, customer.name, customer.order);
    cout << "\t" << customer.name << " arrived." << endl;
}

void remove_head_sll(CustomerNode*& head) {
    // Removes the head customer from the singly linked list

    if (head) {
        CustomerNode* temp = head;
        head = head->next;
        delete temp;
    }
}

void print_sll(const CustomerNode* head) {
    // Prints the singly linked list; mostly for testing

    const CustomerNode* tmp = head;
    while (tmp) {
        cout << tmp->name << " " << tmp->order << ", ";
        tmp = tmp->next;
    }
    cout << endl;
}

void serve_customer_sll(CustomerNode*& head) {
    // Simulates serving the head customer

    if (head) {
        cout << "\t" << head->name << " served " << head->order << endl;
        remove_head_sll(head);
    } else {
        cout << "\t" << "Line is empty." << endl;
    }
}

int prob() {
    // Random int 1-100
    return rand() % 100 + 1;
}

void add_customer_deque(deque <Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers) {
    // Adds a customer to the deque by selecting a random entry in the customers array

    int index = rand() % MAX_CUSTOMERS;
    const Customer& customer = customers[index];

    booth.push_back(customer);
    cout << "\t" << customer.name << " arrived." << endl;
}

void serve_customer_deque(deque <Customer>& booth) {
    // Simulates serving the front customer in the deque

    if (!booth.empty()) {
        const Customer& customer = booth.front();
        cout << "\t" << customer.name << " served " << customer.order << endl;
        booth.pop_front();
    } else {
        cout << "\t" << "Line is empty." << endl;
    }
}

void add_customer_vector(vector <Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers) {
    // Adds a customer to the vector by selecting a random entry in the customers array

    int index = rand() % MAX_CUSTOMERS;
    const Customer& customer = customers[index];

    booth.push_back(customer);
    cout << "\t" << customer.name << " arrived." << endl;
}

int serve_customer_vector(vector <Customer>& booth, int idx) {
    // Simulates serving the front customer in the vector
    // Need to keep track of index of next customer to serve

    if (booth.size() > idx) {
        Customer customer = booth[idx];
        cout << "\t" << customer.name << " sold " << customer.order << " bracelet." << endl;
        idx++;
    } else {
        cout << "\t" << "Line is empty." << endl;
    }
    return idx;
}

void add_customer_list(list <Customer>& booth, const array<Customer, MAX_CUSTOMERS>& customers) {
    // Adds a customer to the list by selecting a random entry in the customers array

    int index = rand() % MAX_CUSTOMERS;
    const Customer& customer = customers[index];

    booth.push_back(customer);
    cout << "\t" << customer.name << " arrived." << endl;
}

void serve_customer_list(list <Customer>& booth) {
    // Simulates serving the front customer in the list

    if (!booth.empty()) {
        const Customer& customer = booth.front();
        cout << "\t" << customer.name << " served " << customer.order << endl;
        booth.pop_front();
    } else {
        cout << "\t" << "Line is empty." << endl;
    }
}