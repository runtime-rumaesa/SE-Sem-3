class Node{
	int key;
	Node* left,right;
	int height;
	
	Node(int key){
		key=key;
		left=right=NULL;
		height=1;
	}
}
int height(Node* n){
	if(n == NULL){
		return -1;
	}
	return n->height;
}

int getBalance(Node* n){
	if(n == NULL){
		return 0;
	}
	return height(n->left) - height(n->right);
}

Node* leftRotate(Node* x){
	Node* y = x->right;
	Node* T2 = y->left;
	
	y->left = x;
	x->right = T2;
	
	x->height = 1 + max(height(x->left), height(x->right));
	y->height = 1 + max(height(y->left), height(y->right));
	
	return y;
}
Node* rightRotate(Node* y){
	Node* x = y->left;
	Node* T2 = x->right;
	
	x->right = y;
	y->left = T2;
	
	x->height = 1 + max(height(x->left), height(x->right));
	y->height = 1 + max(height(y->left), height(y->right));
	
	return x;
}
Node* insert(Node* node, int key){
	if (node == NULL){
		return new Node(key);
	}if (key < node->key)
		node->left = insert(node->left, key);
	else if (key > node->key)
		node->right = insert(node->right, key);
	else
		return node; //duplicate
	
	node->height = 1 + max(height(node->left), height(node->right));
	int balance = getBalance(node);
	
	if(balance > 1){ //left
		if(key < node->left-> key){ // left left
			return rightRotate(node); 
		}else if(key > node->left-> key){
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}
	}
	if(balance < -1){ //right
		if(key > node->right->key){ //right right
			return leftRotate(node);
		}else if(key < node->right->key){
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}
	}
	return node;
}

Node* findMin(Node* node){
	Node* current = node;
	while(current->left != NULL){
		current = current->left;
	}
	return current;
}

Node* delete(Node* root, int key){
	if(root == NULL){
		return root;
	}
	if (key < root->key)
		root->left = deleteNode(root->left, key);
	else if (key > root->key)
		root->right = deleteNode(root->right, key);
	else {
		if(root->left == NULL){  //neither or leaf node
			Node* temp = root->right;
			free(root);
			return temp;
		}else if(root->right == NULL){
			Node* temp = root->left;
			free(root);
			return temp;
		}
		Node* temp = findMin(root->right); //successor
		root->key = temp->key;
		root->right = delete(root->right, temp->key);
	}
	if(root == NULL) return root;
	
	root->height = 1 + max(height(root->left), height(root->right));
	int balance = getBalance(root);
	
	if(balance > 1){ //left
		if(getbalance(root->left) >= 0){ //left left
			return rightRotate(root);
		}else{
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}
	}
	if(balance < -1){ //right
		if(getBalance(root->right) <= 0){ // right right
			return leftRotate(root);
		}else{
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}
	}
	return root;
}

// bst func ====================
bool areIdentical(Node* t1, Node* t2){
    if(t1 == NULL && t2 == NULL) return true;
    if(t1 == NULL || t2 == NULL) return false;

    return (t1->key == t2->key &&
            areIdentical(t1->left, t2->left) &&
            areIdentical(t1->right, t2->right));
}
bool isSubtree(Node* T, Node* S){
    if(S == NULL) return true;
    if(T == NULL) return false;

    if(areIdentical(T, S))
        return true;

    return isSubtree(T->left, S) || isSubtree(T->right, S);
}








