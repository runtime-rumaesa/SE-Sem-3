//chain hashing
#include<iostream>
using namespace std;

class Node{
	public:
	int key;
	Node* next;
	
	Node(int key){
		this->key=key;
		next=NULL;
	}
};

class HashTable{
	private:
	Node** table;
	int size;
	
	int hashFunction(int key){
		return key%size;
	}
	
	public:
		HashTable(int size){
			this->size=size;
			table=new Node*[size];
			
			for(int i=0;i<size;i++){
				table[i]=NULL;
			}
		}
		void insert(int key){
			int index=hashFunction(key);
			Node* n=new Node(key);
			if(table[index]==NULL){
				table[index]=n;
			}else{
				Node* temp=table[index];
				while(temp->next!=NULL){
					temp=temp->next;
				}
				temp->next=n;
			}
		}
		void deleteNode(int key){
			int index=hashFunction(key);
			int temp=table[index];
			int prev=NULL;
			while(temp!=NULL &&  temp->key!=key){
				prev=temp;
				temp=temp->next;
			}
			if(temp==NULL){
				cout<<"Not found"<<endl;
			}
			if(prev==NULL && temp->key==key){
				table[index]=NULL;
				return;
			}
			prev->next=temp->next;
			delete temp;
			
		}
		void display() {
   			for (int i = 0; i < size; i++) {
		        cout << "Bucket " << i << ": ";
		        Node* temp = table[i];
		
		        while (temp != NULL) {
		            cout << temp->key << " -> ";
		            temp = temp->next;
		        }
		        cout << "NULL\n";
		    }
		}

	
};
//Quadratic
=======================
#include <iostream>
#include <string>
using namespace std;

class HashTable {
public:
    int* keys;
    string* values;
    bool* occupied;
    int tableSize;

    HashTable(int size) {
        tableSize = size;
        keys = new int[size];
        values = new string[size];
        occupied = new bool[size];

        for (int i = 0; i < size; i++)
            occupied[i] = false;
    }

    int hashFunction(int key) {
        return key % tableSize;
    }

    // -----------------------------
    // INSERT using Quadratic Probing
    // -----------------------------
    void insert(int key, string value) {
        int index = hashFunction(key);
        int i = 0;

        while (occupied[(index + i*i) % tableSize] && keys[(index + i*i) % tableSize] != key) {
            i++;
            if (i == tableSize)
                return; // table full
        }

        int newIndex = (index + i*i) % tableSize;
        keys[newIndex] = key;
        values[newIndex] = value;
        occupied[newIndex] = true;
    }

    // -----------------------------
    // SEARCH using Quadratic Probing
    // -----------------------------
    string search(int key) {
        int index = hashFunction(key);
        int i = 0;

        while (occupied[(index + i*i) % tableSize]) {
            int newIndex = (index + i*i) % tableSize;

            if (keys[newIndex] == key)
                return values[newIndex];

            i++;
            if (i == tableSize)
                break;
        }
        return "Not Found";
    }

    // -----------------------------
    // REMOVE using Quadratic Probing
    // -----------------------------
    void remove(int key) {
        int index = hashFunction(key);
        int i = 0;

        while (occupied[(index + i*i) % tableSize]) {
            int newIndex = (index + i*i) % tableSize;

            if (keys[newIndex] == key) {
                occupied[newIndex] = false;

                // Reinsert all following items (quadratic probing doesn't chain)
                int j = 1;
                int probe = (newIndex + j*j) % tableSize;

                while (occupied[probe]) {
                    int tempKey = keys[probe];
                    string tempValue = values[probe];
                    occupied[probe] = false;

                    insert(tempKey, tempValue);

                    j++;
                    probe = (newIndex + j*j) % tableSize;
                    if (j == tableSize) break;
                }
                return;
            }

            i++;
            if (i == tableSize)
                break;
        }
    }

    // -----------------------------
    // DISPLAY
    // -----------------------------
    void display() {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "] ";
            if (occupied[i])
                cout << "(" << keys[i] << ", " << values[i] << ")";
            else
                cout << "EMPTY";
            cout << endl;
        }
    }
};

int main() {
    HashTable h(10);


    h.insert(1, "Apple");
    h.insert(11, "Mango");
    h.insert(21, "Banana");
    h.insert(2, "Orange");

    h.display();

    cout << "\nSearch 21: " << h.search(21) << endl;

    h.remove(11);

    cout << "\nAfter deletion:\n";
    h.display();

    return 0;
}
//linear
==========================
#include <iostream>
#include <string>
using namespace std;

class HashTable {
public:
    int* keys;
    string* values;
    bool* occupied;
    int tableSize;

    HashTable(int size) {
        tableSize = size;
        keys = new int[size];
        values = new string[size];
        occupied = new bool[size];

        for (int i = 0; i < size; i++)
            occupied[i] = false;
    }

    int hashFunction(int key) {
        return key % tableSize;
    }

    void insert(int key, string value) {
        int index = hashFunction(key);
        int original = index;

        while (occupied[index] && keys[index] != key) {
            index = (index + 1) % tableSize;
            if (index == original)
                return;
        }

        keys[index] = key;
        values[index] = value;
        occupied[index] = true;
    }

    string search(int key) {
        int index = hashFunction(key);
        int original = index;

        while (occupied[index]) {
            if (keys[index] == key)
                return values[index];

            index = (index + 1) % tableSize;
            if (index == original)
                break;
        }
        return "Not Found";
    }

    void remove(int key) {
        int index = hashFunction(key);
        int original = index;

        while (occupied[index]) {
            if (keys[index] == key) {
                occupied[index] = false;

                int next = (index + 1) % tableSize;
                while (occupied[next]) {
                    int tempKey = keys[next];
                    string tempValue = values[next];

                    occupied[next] = false;
                    insert(tempKey, tempValue);

                    next = (next + 1) % tableSize;
                }
                return;
            }

            index = (index + 1) % tableSize;
            if (index == original)
                break;
        }
    }

    void display() {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "] ";
            if (occupied[i])
                cout << "(" << keys[i] << ", " << values[i] << ")";
            else
                cout << "EMPTY";
            cout << endl;
        }
    }
};

int main() {
    HashTable h(10);

    h.insert(1, "Apple");
    h.insert(11, "Mango");
    h.insert(21, "Banana");
    h.insert(2, "Orange");

    h.display();

    cout << "\nSearch 21: " << h.search(21) << endl;

    h.remove(11);

    cout << "\nAfter deletion:\n";
    h.display();

    return 0;
}