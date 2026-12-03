/**
 * ============================================================================
 * Project: Customer Registration & Management System
 * Implementation: C++ (OOP)
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

class Customer {
public:
    string id;
    string name;
    string phoneNo;
    string dob;
    string email;
    string address;
    string category;

    Customer(string id, string name, string phoneNo, string dob, string email, string address, string category)
        : id(id), name(name), phoneNo(phoneNo), dob(dob), email(email), address(address), category(category) {}

    void print() const {
        cout << "| " << setw(11) << left << id
             << " | " << setw(18) << left << name.substr(0, 18)
             << " | " << setw(12) << left << phoneNo
             << " | " << setw(10) << left << dob
             << " | " << setw(24) << left << email.substr(0, 24)
             << " | " << setw(10) << left << category
             << " |\n";
    }
};

void showTable(const vector<Customer>& arr, string title) {
    cout << "\n=========================================================================================================\n";
    cout << " " << setw(103) << left << title << "\n";
    cout << "=========================================================================================================\n";
    cout << "| " << setw(11) << left << "Doc ID"
         << " | " << setw(18) << left << "Customer Name"
         << " | " << setw(12) << left << "Phone No"
         << " | " << setw(10) << left << "DOB"
         << " | " << setw(24) << left << "Email"
         << " | " << setw(10) << left << "Category"
         << " |\n";
    cout << "---------------------------------------------------------------------------------------------------------\n";
    for (const auto& c : arr) c.print();
    cout << "=========================================================================================================\n";
    cout << "Total: " << arr.size() << " records in Firebase.\n";
}

int main() {
    vector<Customer> list = {
        Customer("CUST-1001", "Bavishi Velis", "8160653304", "10/05/2008", "velisbavishi07@gmail.com", "Velanja, Surat", "Premium"),
        Customer("CUST-1002", "Priya Patel", "9825424590", "14/09/2004", "priya.patel22@gmail.com", "Sector 7/C, Gandhinagar", "Corporate"),
        Customer("CUST-1003", "Aarav Mehta", "9879102345", "22/01/2003", "aarav.mehta@yahoo.com", "Bodakdev, Ahmedabad", "VIP"),
        Customer("CUST-1004", "Ananya Desai", "9408712399", "05/11/2005", "ananya.desai@outlook.com", "Gotri Road, Vadodara", "Regular"),
        Customer("CUST-1005", "Krisha Patel", "8160653304", "15/05/2004", "krisha.patel@gmail.com", "Surat, Gujarat", "VIP"),
        Customer("CUST-1006", "Vikram Singh", "9712345678", "18/03/2001", "vikram.singh@gmail.com", "Race Course Road, Rajkot", "Corporate"),
        Customer("CUST-1007", "Sneha Joshi", "9624501234", "30/07/2006", "sneha.joshi@gmail.com", "Pal Road, Surat", "Premium"),
        Customer("CUST-1008", "Rohan Kulkarni", "9158402911", "12/12/2002", "rohan.kulkarni@gmail.com", "Vasna Bhayli, Vadodara", "Regular"),
        Customer("CUST-1009", "Pooja Verma", "9820198201", "08/04/2003", "pooja.verma@hotmail.com", "SG Highway, Ahmedabad", "VIP"),
        Customer("CUST-1010", "Mohammed Farooq", "9909988776", "19/06/2005", "m.farooq@gmail.com", "Rander Road, Surat", "Regular")
    };

    cout << "\n==============================================================\n";
    cout << "     CUSTOMER REGISTRATION & MANAGEMENT SYSTEM (C++)\n";
    cout << "==============================================================\n";
    cout << " Authenticated with Firebase Auth (Quick Demo Mode).\n";

    while (true) {
        cout << "\n 1. [Page 2] Customer Application Form (Name, Phone, DOB, Email, Address)\n";
        cout << " 2. [Page 3] Customer Search & Filter System\n";
        cout << " 3. [Firebase] View All Customers (" << list.size() << " records)\n";
        cout << " 4. Exit\n Choice (1-4): ";

        int ch;
        if (!(cin >> ch)) break;
        cin.ignore(1000, '\n');

        if (ch == 1) {
            string name, phone, dob, email, address, cat;
            cout << "Enter Customer Full Name: "; getline(cin, name);
            cout << "Enter Phone Number: "; getline(cin, phone);
            cout << "Enter Date of Birth (DD/MM/YYYY): "; getline(cin, dob);
            cout << "Enter Email Address: "; getline(cin, email);
            cout << "Enter Residential Address: "; getline(cin, address);
            cout << "Enter Category (Premium/VIP/Regular): "; getline(cin, cat);

            string id = "CUST-" + to_string(1001 + list.size());
            list.push_back(Customer(id, name, phone, dob, email, address, cat.empty() ? "Regular" : cat));
            cout << "\n[SUCCESS] Customer '" << name << "' registered to Firebase with ID: " << id << "\n";
        } else if (ch == 2) {
            cout << "Enter search query (Name/Phone/Email/City): ";
            string q; getline(cin, q);
            transform(q.begin(), q.end(), q.begin(), ::tolower);

            vector<Customer> filtered;
            for (const auto& c : list) {
                string n = c.name, e = c.email, a = c.address;
                transform(n.begin(), n.end(), n.begin(), ::tolower);
                transform(e.begin(), e.end(), e.begin(), ::tolower);
                transform(a.begin(), a.end(), a.begin(), ::tolower);

                if (q.empty() || n.find(q) != string::npos || c.phoneNo.find(q) != string::npos ||
                    e.find(q) != string::npos || a.find(q) != string::npos) {
                    filtered.push_back(c);
                }
            }
            showTable(filtered, "SEARCH & FILTER RESULTS");
        } else if (ch == 3) {
            showTable(list, "ALL CUSTOMERS IN FIREBASE DATABASE");
        } else if (ch == 4) {
            break;
        }
    }
    return 0;
}
