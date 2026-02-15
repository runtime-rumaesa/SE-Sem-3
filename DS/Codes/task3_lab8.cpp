#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    
    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

int countNodes(Node* root) {
    if (root == NULL) return 0;
    return countNodes(root->left) + countNodes(root->right) + 1;
}

void inorderStore(int arr[], Node* root, int &i) {
    if (root == NULL) return;
    inorderStore(arr, root->left, i);
    arr[i++] = root->data;
    inorderStore(arr, root->right, i);
}

Node* insert(Node* root, int data) {
    if (root == NULL)
        return new Node(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    return root;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

int main() {
    Node* root = new Node(10);
    root->left = new Node(30);
    root->right = new Node(15);
    root->left->left = new Node(20);
    root->right->right = new Node(5);
    root->left->left->left = new Node(25);
    root->right->right->right = new Node(35);
    
    int c = countNodes(root);
    int arr[c];
    int i = 0;
    inorderStore(arr, root, i);

    Node* root2 = NULL;
    for (int j = 0; j < c; j++) {
        root2 = insert(root2, arr[j]);
    }

    cout << "Inorder traversal of the new BST: ";
    inorder(root2);
    cout << endl;

    return 0;
}
