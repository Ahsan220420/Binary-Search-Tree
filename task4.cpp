#include <iostream>
#include <string>

using namespace std;

// BST Structural Element Definition
class BSTBookNode {
public:
    int isbn;
    string title;
    BSTBookNode* left;
    BSTBookNode* right;

    BSTBookNode(int id, string bookTitle) {
        isbn = id;
        title = bookTitle;
        left = nullptr;
        right = nullptr;
    }
};

// Singly Linked List Node Class Definition
class CatalogNode {
public:
    int isbn;
    string title;
    CatalogNode* next;

    CatalogNode(int id, string bookTitle) {
        isbn = id;
        title = bookTitle;
        next = nullptr;
    }
};

class LibrarySystem {
private:
    BSTBookNode* bstRoot;
    CatalogNode* listHead;
    CatalogNode* listTail;

    BSTBookNode* insertHelper(BSTBookNode* current, int id, string title) {
        if (current == nullptr) return new BSTBookNode(id, title);
        if (id < current->isbn) current->left = insertHelper(current->left, id, title);
        else if (id > current->isbn) current->right = insertHelper(current->right, id, title);
        return current;
    }

    // Appends a new node to the end of the singly linked list catalog
    void appendToLinkedList(int id, string title) {
        CatalogNode* newNode = new CatalogNode(id, title);
        if (listHead == nullptr) {
            listHead = newNode;
            listTail = newNode;
        } else {
            listTail->next = newNode;
            listTail = newNode;
        }
    }

    // Recursive Inorder conversion processor
    void convertBSTToCatalogHelper(BSTBookNode* current) {
        if (current == nullptr) return;

        // 1. Process left subtree first
        convertBSTToCatalogHelper(current->left);

        // 2. Append current node to the linked list catalog
        appendToLinkedList(current->isbn, current->title);

        // 3. Process right subtree last
        convertBSTToCatalogHelper(current->right);
    }

    void clearBST(BSTBookNode* current) {
        if (current == nullptr) return;
        clearBST(current->left);
        clearBST(current->right);
        delete current;
    }

public:
    LibrarySystem() {
        bstRoot = nullptr;
        listHead = nullptr;
        listTail = nullptr;
    }

    ~LibrarySystem() {
        clearBST(bstRoot);
        CatalogNode* current = listHead;
        while (current != nullptr) {
            CatalogNode* temp = current->next;
            delete current;
            current = temp;
        }
    }

    void insertBook(int id, string title) {
        bstRoot = insertHelper(bstRoot, id, title);
    }

    void generateSequentialCatalog() {
        // Reset old catalog trace pointers if any exist
        listHead = nullptr;
        listTail = nullptr;
        convertBSTToCatalogHelper(bstRoot);
    }

    void printCatalogList() {
        if (listHead == nullptr) {
            cout << "Catalog is empty." << endl;
            return;
        }
        CatalogNode* temp = listHead;
        while (temp != nullptr) {
            cout << "[ISBN: " << temp->isbn << " | Title: " << temp->title << "] -> \n";
            temp = temp->next;
        }
        cout << "nullptr" << endl;
    }
};

int main() {
    LibrarySystem library;

    // Insert book data unsorted by ISBN into the BST
    library.insertBook(105, "Introduction to Algorithms");
    library.insertBook(101, "Clean Code");
    library.insertBook(108, "Design Patterns");
    library.insertBook(103, "The Pragmatic Programmer");
    library.insertBook(106, "Artificial Intelligence");

    cout << "Books successfully loaded into BST repository structure." << endl;
    cout << "Transforming dynamic tree structure into a flat linked catalog...\n" << endl;

    library.generateSequentialCatalog();

    cout << "--- Sorted Sequential Library Catalog ---" << endl;
    library.printCatalogList();

    return 0;
}