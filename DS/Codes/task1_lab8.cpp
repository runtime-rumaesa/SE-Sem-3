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

void inorderSum(Node* root, int k, int &count, int &sum) {
    if (root == NULL)
        return;

    inorderSum(root->left, k, count, sum);

    count++;
    if (count <= k)
        sum += root->data;
    else
        return; 

    inorderSum(root->right, k, count, sum);
}

int sum(Node* root, int k) {
    int count = 0, sum = 0;
    inorderSum(root, k, count, sum);
    return sum;
}

int main() {
    Node* root = new Node(5);
    root->left = new Node(3);
    root->right = new Node(8);
    root->left->left = new Node(2);
    root->left->right = new Node(4);
    root->right->left = new Node(6);
    root->right->right = new Node(10);

    int k = 3;
    cout << "Sum: " << sum(root, k);
    return 0;
}
