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

int secondLargest(Node* root) {
    Node* temp = root;
	if (root == NULL || root->right == NULL)
        return -1; 
    while (root->right != NULL) {
    	temp = root;
        root = root->right; 
    }
    return temp->data;
}

int main() {
    Node* root = new Node(5);
    root->left = new Node(3);
    root->right = new Node(8);
    root->left->left = new Node(2);
    root->left->right = new Node(4);
    root->right->left = new Node(6);
    root->right->right = new Node(10);
    cout << "Second Largest: " << secondLargest(root);
    return 0;
}
