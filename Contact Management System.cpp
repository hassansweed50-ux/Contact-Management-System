#include <iostream>
#include <string>
#include <cctype>
#include <limits>
using namespace std;

const int TABLE_SIZE = 101;


struct Node {
    int id;
    string name;
    string phone;
    string email;
    Node* next;
    Node(int i, const string& n, const string& p, const string& e)
        : id(i), name(n), phone(p), email(e), next(nullptr) {
    }
};

struct HashEntry {
    int id;
    Node* contact;
    HashEntry* next;
    HashEntry(int i, Node* c) : id(i), contact(c), next(nullptr) {}
};

class HashTable {
    HashEntry* table[TABLE_SIZE];
    int hashFunction(int id) const { return id % TABLE_SIZE; }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    }
    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashEntry* cur = table[i];
            while (cur) {
                HashEntry* tmp = cur;
                cur = cur->next;
                delete tmp;
            }
        }
    }

    
    void insert(int id, Node* contact) {
        int idx = hashFunction(id);
        HashEntry* e = new HashEntry(id, contact);
        e->next = table[idx];
        table[idx] = e;
    }

   
    Node* search(int id) const {
        HashEntry* cur = table[hashFunction(id)];
        while (cur) {
            if (cur->id == id) return cur->contact;
            cur = cur->next;
        }
        return nullptr;
    }

  
        int idx = hashFunction(id);
        HashEntry* cur = table[idx];
        HashEntry* prev = nullptr;
        while (cur) {
            if (cur->id == id) {
                if (prev) prev->next = cur->next;
                else table[idx] = cur->next;
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }
};
class ContactList {
    Node* head;
    Node* tail;
    int count;

public:
    ContactList() : head(nullptr), tail(nullptr), count(0) {}
    ~ContactList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    Node* getHead() const { return head; }
    int size() const { return count; }

    Node* append(int id, const string& n, const string& p, const string& e) {
        Node* node = new Node(id, n, p, e);
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
        count++;
        return node;
    }

    
    bool phoneExists(const string& phone, const Node* ignore = nullptr) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur != ignore && cur->phone == phone) return true;
        return false;
    }

  
    bool remove(int id) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->id == id) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
};

bool isValidID(const string& s, int& out) {
    if (s.empty() || s.size() > 9) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    out = stoi(s);
    return out > 0;
}

bool isValidName(const string& s) {
    if (s.size() < 2 || s.size() > 40) return false;
    bool hasLetter = false;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalpha(c)) hasLetter = true;
        else if (c != ' ') return false;
    }
    return hasLetter;
}

bool isValidPhone(const string& s) {
    if (s.size() != 11) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return s[0] == '0' && s[1] == '1';
}


bool isValidEmail(const string& s) {
    if (s.empty() || s.find(' ') != string::npos) return false;
    size_t at = s.find('@');
    if (at == string::npos || at == 0 || at != s.rfind('@')) return false;
    size_t dot = s.rfind('.');
    if (dot == string::npos || dot < at + 2 || dot == s.size() - 1) return false;
    return true;
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\n"; exit(0); }
    size_t a = s.find_first_not_of(" \t");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

void printContact(const Node* c) {
    cout << "  ID    : " << c->id << "\n"
        << "  Name  : " << c->name << "\n"
        << "  Phone : " << c->phone << "\n"
        << "  Email : " << c->email << "\n";
}
class ContactSystem {
    ContactList list;
    HashTable index;

public:
    void addContact() {
        cout << "\n--- Add New Contact ---\n";
        int id;
        string s = readLine("Enter ID: ");
        if (!isValidID(s, id)) { cout << "[Error] Invalid ID. Use a positive whole number.\n"; return; }
        if (index.search(id)) { cout << "[Error] Duplicate ID. A contact with this ID already exists.\n"; return; }

        string name = readLine("Enter Name: ");
        if (!isValidName(name)) { cout << "[Error] Invalid name. Use letters and spaces only (2-40 chars).\n"; return; }

        string phone = readLine("Enter Phone (11 digits, starts with 01): ");
        if (!isValidPhone(phone)) { cout << "[Error] Invalid phone number.\n"; return; }
        if (list.phoneExists(phone)) { cout << "[Error] Duplicate phone number. It already belongs to another contact.\n"; return; }

        string email = readLine("Enter Email: ");
        if (!isValidEmail(email)) { cout << "[Error] Invalid email address.\n"; return; }

        Node* node = list.append(id, name, phone, email);
        index.insert(id, node);
        cout << "[OK] Contact added successfully.\n";
    }

    void searchContact() {
        cout << "\n--- Search Contact ---\n";
        int id;
        string s = readLine("Enter ID to search: ");
        if (!isValidID(s, id)) { cout << "[Error] Invalid ID.\n"; return; }
        Node* c = index.search(id);
        if (!c) { cout << "[Not Found] No contact with ID " << id << ".\n"; return; }
        cout << "[Found]\n";
        printContact(c);
    }

    void editContact() {
        cout << "\n--- Edit Contact ---\n";
        int id;
        string s = readLine("Enter ID to edit: ");
        if (!isValidID(s, id)) { cout << "[Error] Invalid ID.\n"; return; }
        Node* c = index.search(id);
        if (!c) { cout << "[Not Found] No contact with ID " << id << ".\n"; return; }

        cout << "Current data:\n";
        printContact(c);
        cout << "(Press Enter to keep the current value)\n";

        string name = readLine("New Name: ");
        if (!name.empty() && !isValidName(name)) { cout << "[Error] Invalid name. Nothing changed.\n"; return; }

        string phone = readLine("New Phone: ");
        if (!phone.empty()) {
            if (!isValidPhone(phone)) { cout << "[Error] Invalid phone number. Nothing changed.\n"; return; }
            if (list.phoneExists(phone, c)) { cout << "[Error] Duplicate phone number. Nothing changed.\n"; return; }
        }

        string email = readLine("New Email: ");
        if (!email.empty() && !isValidEmail(email)) { cout << "[Error] Invalid email address. Nothing changed.\n"; return; }

        if (!name.empty()) c->name = name;
        if (!phone.empty()) c->phone = phone;
        if (!email.empty()) c->email = email;
        cout << "[OK] Contact updated successfully.\n";
    }

    void deleteContact() {
        cout << "\n--- Delete Contact ---\n";
        int id;
        string s = readLine("Enter ID to delete: ");
        if (!isValidID(s, id)) { cout << "[Error] Invalid ID.\n"; return; }
        if (!index.search(id)) { cout << "[Not Found] No contact with ID " << id << ".\n"; return; }
        index.remove(id);
        list.remove(id);
        cout << "[OK] Contact deleted successfully.\n";
    }

    void displayAll() const {
        cout << "\n--- All Contacts (" << list.size() << ") ---\n";
        if (!list.getHead()) { cout << "No contacts stored yet.\n"; return; }
        int n = 1;
        for (Node* cur = list.getHead(); cur; cur = cur->next) {
            cout << "#" << n++ << "\n";
            printContact(cur);
            cout << "  ------------------------\n";
        }
    }
};

void showMenu() {
    cout << "\n==============================\n"
        << "   CONTACT MANAGEMENT SYSTEM\n"
        << "==============================\n"
        << "1. Add New Contact\n"
        << "2. Search Contact\n"
        << "3. Edit Contact\n"
        << "4. Delete Contact\n"
        << "5. Display All Contacts\n"
        << "6. Exit\n"
        << "------------------------------\n";
}

int main() {
    ContactSystem system;
    while (true) {
        showMenu();
        string choice = readLine("Enter your choice: ");
        if (choice == "1") system.addContact();
        else if (choice == "2") system.searchContact();
        else if (choice == "3") system.editContact();
        else if (choice == "4") system.deleteContact();
        else if (choice == "5") system.displayAll();
        else if (choice == "6") { cout << "Goodbye!\n"; break; }
        else cout << "[Error] Invalid choice. Please enter a number from 1 to 6.\n";
    }
    return 0;
}