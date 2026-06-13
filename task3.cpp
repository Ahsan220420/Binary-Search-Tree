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

class IdentityTree {
public:
    Node* root;

    IdentityTree() {
        root = nullptr;
    }

    Node* insert(Node* current, int val) {
        if (current == nullptr) return new Node(val);
        if (val < current->data) current->left = insert(current->left, val);
        else if (val > current->data) current->right = insert(current->right, val);
        return current;
    }

    void inorder(Node* current) {
        if (current == nullptr) return;
        inorder(current->left);
        cout << current->data << " ";
        inorder(current->right);
    }

    // Recursive utility function comparing data metrics and topologies
    bool isIdentical(Node* root1, Node* root2) {
        // Base Case: Both subtrees are empty at this branch endpoint
        if (root1 == nullptr && root2 == nullptr) {
            return true;
        }
        
        // Base Case: Structural mismatch (one is empty, the other is not)
        if (root1 == nullptr || root2 == nullptr) {
            return false;
        }

        // Structural check: Compare current node data, then evaluate left and right subtrees
        return (root1->data == root2->data) && 
               isIdentical(root1->left, root2->left) && 
               isIdentical(root1->right, root2->right);
    }

    void clearTree(Node* current) {
        if (current == nullptr) return;
        clearTree(current->left);
        clearTree(current->right);
        delete current;
    }
};

int main() {
    IdentityTree tree1, tree2, tree3;

    // Sequence 1 Setup
    int seq1[] = {50, 30, 70, 20, 40};
    for(int x : seq1) tree1.root = tree1.insert(tree1.root, x);

    // Sequence 2 Setup (Identical data and structure to tree1)
    int seq2[] = {50, 30, 70, 20, 40};
    for(int x : seq2) tree2.root = tree2.insert(tree2.root, x);

    // Sequence 3 Setup (Same data values, but different structural topology)
    int seq3[] = {30, 20, 50, 40, 70};
    for(int x : seq3) tree3.root = tree3.insert(tree3.root, x);

    cout << "Tree 1 Inorder Output: "; tree1.inorder(tree1.root); cout << endl;
    cout << "Tree 2 Inorder Output: "; tree2.inorder(tree2.root); cout << endl;
    cout << "Tree 3 Inorder Output: "; tree3.inorder(tree3.root); cout << endl;

    cout << "\n--- Identity Evaluations ---" << endl;
    
    cout << "Comparing Tree 1 with Tree 2: ";
    if (tree1.isIdentical(tree1.root, tree2.root)) cout << "Identical (Structure & Data match)" << endl;
    else cout << "Not Identical" << endl;

    cout << "Comparing Tree 1 with Tree 3: ";
    if (tree1.isIdentical(tree1.root, tree3.root)) cout << "Identical (Structure & Data match)" << endl;
    else cout << "Not Identical (Structural topology mismatch)" << endl;

    // Clean up memory allocation
    tree1.clearTree(tree1.root);
    tree2.clearTree(tree2.root);
    tree3.clearTree(tree3.root);

    return 0;
}