#include<iostream>
#include<string>
using namespace std;

int n = 6;

class Node {
public:
    string word;
    int count;
    Node* next;

    Node(string w) {
        word = w;
        count = 1;
        next = NULL;
    }
};

Node* table[6] = {NULL};

int hashFunction(string word) {
    int sum = 0;
    for(char c : word) {
        sum += c;
    }
    return sum % n;
}

void insertOrUpdate(string word) {
    int ind = hashFunction(word);
    Node* head = table[ind];

    if(head == NULL) {
        table[ind] = new Node(word);
        return;
    }

    Node* temp = head;
    while(temp != NULL) {
        if(temp->word == word) {
            temp->count++;
            return;
        }
        temp = temp->next;
    }

    Node* newNode = new Node(word);
    newNode->next = head;
    table[ind] = newNode;
}

Node* highestFrequency() {
    int maxCount = 0;
    Node* maxNode = NULL;

    for(int i = 0; i < n; i++) {
        Node* temp = table[i];
        while(temp != NULL) {
            if(temp->count > maxCount) {
                maxCount = temp->count;
                maxNode = temp;
            }
            temp = temp->next;
        }
    }
    return maxNode;
}

int main() {
    string words[] = {"the", "cat", "and", "the", "dog", "and", "the", "mouse"};
    int size = 8;

    for(int i = 0; i < size; i++) {
        insertOrUpdate(words[i]);
    }

    Node* mx = highestFrequency();
    cout << "Highest frequency word: " << mx->word << " (" << mx->count << ")" << endl;

    cout << "\nHash Table:\n";
    for(int i = 0; i < n; i++) {
        cout << i << ": ";
        Node* temp = table[i];
        while(temp != NULL) {
            cout << temp->word << "(" << temp->count << ") -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
}
