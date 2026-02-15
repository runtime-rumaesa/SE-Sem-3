#include <iostream>
using namespace std;

class Node {
public:
    float key;
    string dep;
    Node *left;
    Node *right;
    int height;
};

int height(Node *N) {
    if (N == NULL)
        return -1;
    return N->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

Node *newNode(float key, string dep) {
    Node *node = new Node();
    node->dep = dep;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 0;
    return node;
}

Node *rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

Node *leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalanceFactor(Node *N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}

Node *insertNode(Node *node, float key, string dep) {
    if (node == NULL)
        return newNode(key, dep);

    if (key < node->key)
        node->left = insertNode(node->left, key, dep);
    else if (key > node->key)
        node->right = insertNode(node->right, key, dep);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balanceFactor = getBalanceFactor(node);

    if (balanceFactor > 1) {
        if (key < node->left->key)
            return rightRotate(node);
        else {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
    }

    if (balanceFactor < -1) {
        if (key > node->right->key)
            return leftRotate(node);
        else {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
    }

    return node;
}

int count(Node *root){ 
    if(root == NULL) return 0; 
    return 1 + count(root->left) + count(root->right); 
}

void inorder(Node *root, Node* arr[], int &i){
    if(root == NULL) return;
    inorder(root->left, arr, i);
    arr[i++] = root;
    inorder(root->right, arr, i);
}

float avg(Node* root, string dep, float &sum, float &cnt){
    if(root == NULL) return 0;
    avg(root->left, dep, sum, cnt);
    if(root->dep == dep){
        sum += root->key;
        cnt++;
    }
    avg(root->right, dep, sum, cnt);
    return (cnt == 0 ? 0 : sum/cnt);
}

void top(Node* root, string dep){
    int c = count(root);
    Node** arr = new Node*[c];
    int i = 0;
    inorder(root, arr, i);
    for(int j = c - 1; j >= 0; j--){
        if(arr[j]->dep == dep){
            cout << "Top performer of " << dep << ": " << arr[j]->key << endl;
            delete[] arr;
            return;
        }
    }
    cout << "No students in " << dep << endl;
    delete[] arr;
}

int main() {
    Node *root = NULL;
    root = insertNode(root, 3.33, "SE");
    root = insertNode(root, 1.33, "SE");
    root = insertNode(root, 3.56, "SE");
    root = insertNode(root, 2.9, "SE");

    Node *root2 = NULL;
    root2 = insertNode(root2, 2.21, "DS");
    root2 = insertNode(root2, 1.96, "DS");
    root2 = insertNode(root2, 2.69, "DS");
    root2 = insertNode(root2, 1.91, "DS");

    int c = count(root);
    Node** arr = new Node*[c];
    int i = 0;
    inorder(root, arr, i);

    for(int j = 0; j < c; j++){
        root2 = insertNode(root2, arr[j]->key, arr[j]->dep);
    }

    delete[] arr;

    top(root2, "SE");
    top(root2, "DS");

    float sum = 0, cnt = 0;
    cout << "Average SE GPA: " << avg(root2, "SE", sum, cnt) << endl;

    sum = 0; cnt = 0;
    cout << "Average DS GPA: " << avg(root2, "DS", sum, cnt) << endl;

    return 0;
}
