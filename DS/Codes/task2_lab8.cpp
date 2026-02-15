#include <iostream>
using namespace std;

struct Node {
    int id;
    int packageCount;
    Node* left;
    Node* right;

    Node(int id, int count) {
        this->id = id;
        this->packageCount = count;
        left = right = NULL;
    }
};

Node* insert(Node* root, int id, int count) {
    if (root == NULL)
        return new Node(id, count);
    if (count < root->packageCount)
        root->left = insert(root->left, id, count);
    else if (count > root->packageCount)
        root->right = insert(root->right, id, count);
    return root;
}

Node* search(Node* root, int count) {
    if (root == NULL || root->packageCount == count)
        return root;
    if (count < root->packageCount)
        return search(root->left, count);
    else
        return search(root->right, count);
}

Node* findMin(Node* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int count) {
    if (root == NULL)
        return NULL;
    if (count < root->packageCount)
        root->left = deleteNode(root->left, count);
    else if (count > root->packageCount)
        root->right = deleteNode(root->right, count);
    else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        } else if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* temp = findMin(root->right);
            root->id = temp->id;
            root->packageCount = temp->packageCount;
            root->right = deleteNode(root->right, temp->packageCount);
        }
    }
    return root;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << "Center ID: " << root->id << ", Packages: " << root->packageCount << endl;
        inorder(root->right);
    }
}

int main() {
    Node* root = NULL;
    root = insert(root, 101, 250);
    root = insert(root, 50, 180);
    root = insert(root, 150, 300);
    root = insert(root, 120, 220);
    root = insert(root, 170, 270);

    cout << "Delivery Center Report (Sorted by Package Count)\n";
    inorder(root);

    int searchCount = 220;
    Node* found = search(root, searchCount);
    if (found)
        cout << "\nCenter with " << searchCount << " packages found (ID: " << found->id << ").\n";
    else
        cout << "\nNo center found with " << searchCount << " packages.\n";

    root = deleteNode(root, 300);
    cout << "\nAfter deleting center with 300 packages:\n";
    inorder(root);

    return 0;
}
