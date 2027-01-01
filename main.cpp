#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void loadContacts() {
    ifstream file("contacts.txt");
    Contact c;
    while (getline(file, c.name) && getline(file, c.phone) && getline(file, c.email)) {
        contacts.push_back(c);
    }
}

void saveContacts() {
    ofstream file("contacts.txt");
    for (const Contact &c : contacts) {
        file << c.name << "\n" << c.phone << "\n" << c.email << "\n";
    }
}

void addContact() {
    Contact c;
    cin.ignore();
    cout << "Name: ";  getline(cin, c.name);
    cout << "Phone: "; getline(cin, c.phone);
    cout << "Email: "; getline(cin, c.email);
    contacts.push_back(c);
    saveContacts();
    cout << "Contact saved.\n";
}

void showAll() {
    if (contacts.empty()) {
        cout << "No contacts yet.\n";
        return;
    }
    for (size_t i = 0; i < contacts.size(); i++) {
        cout << i + 1 << ". " << contacts[i].name << " | "
             << contacts[i].phone << " | " << contacts[i].email << "\n";
    }
}

void searchContact() {
    string key;
    cin.ignore();
    cout << "Search (partial name works): ";
    getline(cin, key);
    bool found = false;
    for (const Contact &c : contacts) {
        if (toLower(c.name).find(toLower(key)) != string::npos) {
            cout << c.name << " | " << c.phone << " | " << c.email << "\n";
            found = true;
        }
    }
    if (!found) cout << "No match found.\n";
}

void deleteContact() {
    string key;
    cin.ignore();
    cout << "Enter full name to delete: ";
    getline(cin, key);
    for (size_t i = 0; i < contacts.size(); i++) {
        if (toLower(contacts[i].name) == toLower(key)) {
            contacts.erase(contacts.begin() + i);
            saveContacts();
            cout << "Contact deleted.\n";
            return;
        }
    }
    cout << "Contact not found.\n";
}

int main() {
    loadContacts();
    int choice;
    do {
        cout << "\n1. Add  2. Show all  3. Search  4. Delete  5. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) addContact();
        else if (choice == 2) showAll();
        else if (choice == 3) searchContact();
        else if (choice == 4) deleteContact();
    } while (choice != 5);
    cout << "Goodbye!\n";
    return 0;
}
