#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    Node* root;

    // Recursive helper for insertion
    Node* insertHelper(Node* current, int val) {
        // Base Case: found insertion spot
        if (current == nullptr) {
            return new Node(val);
        }

        // Enforce the BST property while rejecting duplicate keys
        if (val < current->data) {
            current->left = insertHelper(current->left, val);
        } else if (val > current->data) {
            current->right = insertHelper(current->right, val);
        }
        
        return current;
    }

    // Recursive helper for Inorder traversal (Left -> Root -> Right)
    void inorderHelper(Node* current) {
        if (current == nullptr) return;
        inorderHelper(current->left);
        cout << current->data << " ";
        inorderHelper(current->right);
    }

    // Recursive helper for Preorder traversal (Root -> Left -> Right)
    void preorderHelper(Node* current) {
        if (current == nullptr) return;
        cout << current->data << " ";
        preorderHelper(current->left);
        preorderHelper(current->right);
    }

    // Recursive helper for Postorder traversal (Left -> Right -> Root)
    void postorderHelper(Node* current) {
        if (current == nullptr) return;
        postorderHelper(current->left);
        postorderHelper(current->right);
        cout << current->data << " ";
    }

    // Recursive helper for key searching
    bool searchHelper(Node* current, int key) {
        // Base Case: empty tree segment or non-existent key
        if (current == nullptr) {
            return false;
        }
        // Base Case: exact match discovered
        if (current->data == key) {
            return true;
        }

        // Branch targeting following sorting constraints
        if (key < current->data) {
            return searchHelper(current->left, key);
        } else {
            return searchHelper(current->right, key);
        }
    }

    void clearTree(Node* current) {
        if (current == nullptr) return;
        clearTree(current->left);
        clearTree(current->right);
        delete current;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        clearTree(root);
    }

    void insert(int val) {
        root = insertHelper(root, val);
    }

    void displayInorder() {
        inorderHelper(root);
        cout << endl;
    }

    void displayPreorder() {
        preorderHelper(root);
        cout << endl;
    }

    void displayPostorder() {
        postorderHelper(root);
        cout << endl;
    }

    bool search(int key) {
        return searchHelper(root, key);
    }
};

int main() {
    BST tree;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    cout << "Inserting sequence: 50 30 70 20 40 60 80" << endl;
    for (int i = 0; i < n; i++) {
        tree.insert(values[i]);
    }

    cout << "\n--- BST Traversals ---" << endl;
    cout << "Inorder (Sorted Order):   ";
    tree.displayInorder();
    cout << "Preorder (Tree Structure): ";
    tree.displayPreorder();
    cout << "Postorder (Bottom-Up):    ";
    tree.displayPostorder();

    cout << "\n--- Key Search In Tree ---" << endl;
    int searchKeys[] = {40, 95};
    for (int i = 0; i < 2; i++) {
        cout << "Searching for key (" << searchKeys[i] << "): ";
        if (tree.search(searchKeys[i])) {
            cout << "Key found in BST" << endl;
        } else {
            cout << "Key not found in BST" << endl;
        }
    }

    return 0;
}