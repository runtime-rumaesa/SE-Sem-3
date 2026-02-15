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
Node* insert(Node* root, int val) {
    if (root == NULL)
        return new Node(val);
    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);
    return root;
}

Node* findLCA(Node* root, int a, int b){
	if(root == NULL) return root;
	
	if(root->data < a && root->data < b){
		return findLCA(root->right, a, b);
	}else if(root->data > a && root->data > b){
		return findLCA(root->left, a, b);
	}
}

int findDistance(Node* root, int val) {
    int distance = 0;
    while (root->data != val) {
        if (val < root->data)
            root = root->left;
        else
            root = root->right;
        distance++;
    }
    return distance;
}
int main() {
    Node* root = NULL;
    root = insert(root, 8);
    root = insert(root, 4);
    root = insert(root, 10);
    root = insert(root, 2);
    root = insert(root, 6);
    root = insert(root, 12);

    int a = 2, b = 10;
    int dist_a = findDistance(root, a);
    int dist_b = findDistance(root, b);
    int total = dist_a + dist_b;
    
    cout << "Distance between checkpoints " << a << " and " << b << " is: "
         << total << endl;

    return 0;
}