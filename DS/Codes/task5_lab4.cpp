#include <iostream>
using namespace std;

void combSort(int arr[], int n){
    float shrink = 1.3;
    int gap = n;
    bool swapped = true;
    
    while(gap > 1 || swapped){
        gap = (int)(gap / shrink);
        if(gap < 1){
            gap = 1;   // <-- you missed the semicolon earlier
        }
        swapped = false;
        
        for(int i = 0; i + gap < n; ++i){
            if(arr[i] > arr[i+gap]){
                int temp = arr[i];
                arr[i] = arr[i+gap];
                arr[i+gap] = temp;
                swapped = true;
            }
        }
    }
}

class Node {
public:
    int seat;
    Node* next;
    
    Node(int s){
        seat = s;
        next = NULL;
    }
};

class linkedlist {
public:
    Node *head, *tail;
    
    linkedlist(){
        head = NULL;
        tail = NULL;
    }
    
    void insertHead(int val){
        Node *n = new Node(val);
        if(head == NULL && tail == NULL){
            head = n;
            tail = n;
        } else {
            n->next = head;
            head = n;
        }
    }

    void insertTail(int val){
        Node *n = new Node(val);
        if(head == NULL && tail == NULL){
            head = n;
            tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
    }

    void display(){
        Node* temp = head;
        while(temp != NULL){
            cout << temp->seat << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    int countNodes(){
        int count = 0;
        Node* temp = head;
        while(temp != NULL){
            count++;
            temp = temp->next;
        }
        return count;
    }

    void toArray(int arr[]){
        Node* temp = head;
        int i = 0;
        while(temp != NULL){
            arr[i++] = temp->seat;
            temp = temp->next;
        }
    }

    void fromArray(int arr[]){
        Node* temp = head;
        int i = 0;
        while(temp != NULL){
            temp->seat = arr[i++];
            temp = temp->next;
        }
    }

    void sortWithCombSort(){
        int n = countNodes();
        if(n <= 1) return;
        
        int* arr = new int[n];
        toArray(arr);

        combSort(arr, n);

        fromArray(arr);
        delete[] arr;
    }

    bool linearSearch(int key){
        Node* temp = head;
        while(temp != NULL){
            if(temp->seat == key) return true;
            temp = temp->next;
        }
        return false;
    }
};

int main(){
    linkedlist seats;

    seats.insertTail(15);
    seats.insertTail(3);
    seats.insertTail(27);
    seats.insertTail(10);
    seats.insertTail(8);

    cout << "Original seat list: ";
    seats.display();

    seats.sortWithCombSort();

    cout << "Sorted seat list: ";
    seats.display();

    int key;
    cout << "Enter seat number to check availability: ";
    cin >> key;

    if(seats.linearSearch(key))
        cout << "Seat already BOOKED" << endl;
    else
        cout << "Seat AVAILABLE" << endl;

    return 0;
}
