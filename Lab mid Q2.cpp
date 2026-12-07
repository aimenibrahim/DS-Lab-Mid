#include <iostream>
using namespace std;

// Structure of an AVL tree node
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    // Initialize a new node
    Node(int value) {
        key = value;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

// Return the height of a node
int height(Node* n) {
    if (n == NULL) {
        return 0;
    }

    return n->height;
}

// Find the greater of two numbers without using max()
int maximum(int a, int b) {
    if (a > b) {
        return a;
    }

    return b;
}

// Calculate the balance factor of a node
int getBalance(Node* n) {
    if (n == NULL) {
        return 0;
    }

    return height(n->left) - height(n->right);
}

// Perform a right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    // Perform the rotation
    x->right = y;
    y->left = temp;

    // Update the height of the lower node
    y->height = 1 + maximum(
        height(y->left),
        height(y->right)
    );

    // Update the height of the new root
    x->height = 1 + maximum(
        height(x->left),
        height(x->right)
    );

    return x;
}

// Perform a left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    // Perform the rotation
    y->left = x;
    x->right = temp;

    // Update the height of the lower node
    x->height = 1 + maximum(
        height(x->left),
        height(x->right)
    );

    // Update the height of the new root
    y->height = 1 + maximum(
        height(y->left),
        height(y->right)
    );

    return y;
}

// Insert a key and balance the AVL tree
Node* insert(Node* root, int key) {

    // Step 1: Perform normal BST insertion
    if (root == NULL) {
        return new Node(key);
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    }
    else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    else {
        // Do not insert duplicate values
        return root;
    }

    // Step 2: Update the height of the current node
    root->height = 1 + maximum(
        height(root->left),
        height(root->right)
    );

    // Step 3: Calculate the balance factor
    int balance = getBalance(root);

    // Step 4: Check and fix all four AVL cases

    // LL Case: Right rotation
    if (balance > 1 && key < root->left->key) {
        cout << "LL rotation at node "
             << root->key << endl;

        return rightRotate(root);
    }

    // RR Case: Left rotation
    if (balance < -1 && key > root->right->key) {
        cout << "RR rotation at node "
             << root->key << endl;

        return leftRotate(root);
    }

    // LR Case: Left rotation, then right rotation
    if (balance > 1 && key > root->left->key) {
        cout << "LR rotation at node "
             << root->key << endl;

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // RL Case: Right rotation, then left rotation
    if (balance < -1 && key < root->right->key) {
        cout << "RL rotation at node "
             << root->key << endl;

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    // Return the root if no rotation is required
    return root;
}

// Print the tree sideways
void printTree(Node* root, int space) {
    if (root == NULL) {
        return;
    }

    // Increase spacing between tree levels
    space = space + 5;

    // Print the right subtree first
    printTree(root->right, space);

    cout << endl;

    // Print spaces before the node
    for (int i = 5; i < space; i++) {
        cout << " ";
    }

    cout << root->key << endl;

    // Print the left subtree
    printTree(root->left, space);
}

// Print the tree in preorder
void preorder(Node* root) {
    if (root == NULL) {
        return;
    }

    cout << root->key << " ";

    preorder(root->left);
    preorder(root->right);
}

// Print the tree in inorder
void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);

    cout << root->key << " ";

    inorder(root->right);
}

int main() {
    Node* root = NULL;

    // Insert the exact sequence given in the question
    int values[12] = {
        110, 10, 20, 120, 100, 40,
        60, 50, 70, 80, 30, 90
    };

    // Insert each key and display the resulting tree
    for (int i = 0; i < 12; i++) {
        cout << "\nInserting: " << values[i] << endl;

        root = insert(root, values[i]);

        cout << "Tree after insertion:" << endl;

        printTree(root, 0);

        cout << "\n------------------------" << endl;
    }

    // Display the final preorder traversal
    cout << "\nFinal Preorder Traversal: ";
    preorder(root);

    // Display the final inorder traversal
    cout << "\nFinal Inorder Traversal: ";
    inorder(root);

    cout << endl;

    return 0;
}
