#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <limits>

using namespace std;

struct Product {
    string name, store, unit;
    double price = 0.0;
    int qty = 0;
};

struct TrieNode {
    map<char, TrieNode*> children;
    Product* data = nullptr;
    bool isEndOfWord = false;
};

static void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
static void insert(TrieNode* root, const Product& p) {
    TrieNode* curr = root;
    for (char ch : p.name) {
        if (curr->children.find(ch) == curr->children.end())
            curr->children[ch] = new TrieNode();
        curr = curr->children[ch];
    }
    if (curr->isEndOfWord) delete curr->data;
    curr->isEndOfWord = true;
    curr->data = new Product(p);
}

void displayProduct(const Product* p) {
    if (p) cout << p->name << " (" << p->store << ") - " << p->price << " UAH" << endl;
}

void displayAll(TrieNode* root) {
    if (!root) return;
    if (root->isEndOfWord) displayProduct(root->data);
    for (auto it = root->children.begin(); it != root->children.end(); ++it) 
        displayAll(it->second);
}

Product* search(TrieNode* root, string name) {
    TrieNode* curr = root;
    for (char ch : name) {
        if (curr->children.find(ch) == curr->children.end()) return nullptr;
        curr = curr->children[ch];
    }
    return (curr && curr->isEndOfWord) ? curr->data : nullptr;
}

void filterByStore(TrieNode* root, string store) {
    if (!root) return;
    if (root->isEndOfWord && root->data->store == store) displayProduct(root->data);
    for (auto it = root->children.begin(); it != root->children.end(); ++it) 
        filterByStore(it->second, store);
}

bool remove(TrieNode* root, string name) {
    TrieNode* curr = root;
    for (char ch : name) {
        if (curr->children.find(ch) == curr->children.end()) return false;
        curr = curr->children[ch];
    }
    if (curr->isEndOfWord) {
        curr->isEndOfWord = false;
        delete curr->data;
        curr->data = nullptr;
        return true;
    }
    return false;
}

int main() {
    TrieNode* root = new TrieNode();
    int choice;
    while (true) {
        cout << "\n--- TRIE TREE MENU ---\n1. Add/Edit Product\n2. Search by Name\n3. Show All\n4. Filter by Store\n5. Delete Product\n0. Exit\nChoice: ";
        if (!(cin >> choice)) { clearBuffer(); continue; }
        if (choice == 0) break;
        if (choice == 1) {
            Product p;
            cout << "Name: "; cin >> p.name;
            cout << "Store: "; cin >> p.store;
            cout << "Price: "; cin >> p.price;
            cout << "Qty: "; cin >> p.qty;
            cout << "Unit: "; cin >> p.unit;
            insert(root, p);
        }
        else if (choice == 2) {
            string n; cout << "Enter name to search: "; cin >> n;
            Product* p = search(root, n);
            if (p) cout << "Found: Store: " << p->store << " | Price: " << p->price << " UAH" << endl;
            else cout << "Not found." << endl;
        }
        else if (choice == 3) displayAll(root);
        else if (choice == 4) {
            string s; cout << "Store: "; cin >> s;
            filterByStore(root, s);
        }
        else if (choice == 5) {
            string n; cout << "Name to delete: "; cin >> n;
            if (remove(root, n)) cout << "Deleted." << endl;
        }
    }
    return 0;
}