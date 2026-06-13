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

class BSTDeletion {
private:
    Node* root;

    Node* insertHelper(Node* current, int val) {
        if (current == nullptr) return new Node(val);
        if (val < current->data) current->left = insertHelper(current->left, val);
        else if (val > current->data) current->right = insertHelper(current->right, val);
        return current;
    }

    // Find the minimum value in a subtree (used to find the inorder successor)
    Node* findMin(Node* current) {
        while (current && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    // Recursive helper handling structural variations on deletion
    Node* deleteHelper(Node* current, int key) {
        // Edge Case: Key not found in an empty branch or tree
        if (current == nullptr) {
            return nullptr;
        }

        // Navigate left or right to locate target node
        if (key < current->data) {
            current->left = deleteHelper(current->left, key);
        } else if (key > current->data) {
            current->right = deleteHelper(current->right, key);
        } 
        // Target node found
        else {
            // Case 1 & Case 2: Node has no children (Leaf) or only one child
            if (current->left == nullptr) {
                Node* temp = current->right;
                delete current;
                return temp; // Connects parent directly to child
            } else if (current->right == nullptr) {
                Node* temp = current->left;
                delete current;
                return temp; // Connects parent directly to child
            }

            // Case 3: Node has two children
            // Fetch the Inorder Successor (smallest node in the right subtree)
            Node* temp = findMin(current->right);
            
            // Overwrite current node value with successor data
            current->data = temp->data;
            
            // Delete the duplicate successor node from its original location
            current->right = deleteHelper(current->right, temp->data);
        }
        return current;
    }

    void inorderHelper(Node* current) {
        if (current == nullptr) return;
        inorderHelper(current->left);
        cout << current->data << " ";
        inorderHelper(current->right);
    }

    void clearTree(Node* current) {
        if (current == nullptr) return;
        clearTree(current->left);
        clearTree(current->right);
        delete current;
    }

public:
    BSTDeletion() {
        root = nullptr;
    }

    ~BSTDeletion() {
        clearTree(root);
    }

    void insert(int val) {
        root = insertHelper(root, val);
    }

    void remove(int key) {
        root = deleteHelper(root, key);
    }

    void displayInorder() {
        inorderHelper(root);
        cout << endl;
    }
};

int main() {
    BSTDeletion tree;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) tree.insert(values[i]);

    cout << "Original tree: ";
    tree.displayInorder();

    cout << "\nExecuting Deletion Case 1 (Leaf Node: 20)..." << endl;
    tree.remove(20);
    cout << "Tree status:   ";
    tree.displayInorder();

    cout << "\nExecuting Deletion Case 2 (Single Child Node: 30)..." << endl;
    tree.remove(30);
    cout << "Tree status:   ";
    tree.displayInorder();

    cout << "\nExecuting Deletion Case 3 (Two Children Root Node: 50)..." << endl;
    tree.remove(50);
    cout << "Tree status:   ";
    tree.displayInorder();

    return 0;
}