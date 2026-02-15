#include <iostream>
using namespace std;
class Node {
	public: 
    int data;
    Node* next;
    Node(){
	}
    Node(int d) {
        data = d;
        next = NULL;
    }
};
Node* add(Node* n1, Node* n2){
	Node* n3 = new Node();
	Node* temp = n3;
	int carry = 0, x, y;
	Node* temp1 = n1;
	Node* temp2 = n2;
	while(temp1 != NULL || temp2 != NULL || carry != 0){
		if(temp1 == NULL){
			x = 0;
		}else{
			x = temp1->data;
			temp1 = temp1->next;
		}
		if(temp2 == NULL){
			y = 0;
		}else{
			y = temp2->data;
			temp2 = temp2->next;
		}
		int sum = x + y + carry;
		carry = sum/10;
		sum = sum % 10;
		Node* n = new Node(sum);
		temp->next = n;
		temp = temp->next;
	
	}
	return n3->next;
}

int main() {
    // Example: (2 -> 4 -> 3) + (5 -> 6 -> 4)
    Node* n1 = new Node(2);
    n1->next = new Node(4);
    n1->next->next = new Node(3);

    Node* n2 = new Node(5);
    n2->next = new Node(6);
    n2->next->next = new Node(4);

    Node* result = add(n1, n2);

    // Print result
    while (result != NULL) {
        cout << result->data;
        if (result->next) cout << " -> ";
        result = result->next;
    }
    cout << endl; // Output: 7 -> 0 -> 8

    return 0;
}