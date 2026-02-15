#include <iostream>
#include <utility>
using namespace std;

class Node {
public:
    int time;
    int serverID;
    int indexInServer;

    Node(int t, int id, int idx) {
        time = t;
        serverID = id;
        indexInServer = idx;
    }
};

int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return (2 * i) + 1; }
int rightChild(int i) { return (2 * i) + 2; }

void heapify(Node* heap[], int size, int i) {
    int smallest = i;
    int left = leftChild(i);
    int right = rightChild(i);

    if (left < size && heap[left]->time < heap[smallest]->time)
        smallest = left;
    if (right < size && heap[right]->time < heap[smallest]->time)
        smallest = right;

    if (smallest != i) {
        swap(heap[i], heap[smallest]);
        heapify(heap, size, smallest);
    }
}

void heapifyDown(Node* heap[], int size, int i) {
    heapify(heap, size, i);
}

void buildHeap(Node* heap[], int size) {
    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(heap, size, i);
}

Node* extractMin(Node* heap[], int &size) {
    if (size <= 0) return nullptr;

    Node* root = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(heap, size, 0);
    return root;
}

int main() {
    Node* server1[] = {
        new Node(12, 1, 0), new Node(45, 1, 1), new Node(56, 1, 2)
    };
    int size1 = 3;

    Node* server2[] = {
        new Node(13, 2, 0), new Node(19, 2, 1), new Node(25, 2, 2)
    };
    int size2 = 3;

    Node* server3[] = {
        new Node(11, 3, 0), new Node(22, 3, 1), new Node(28, 3, 2)
    };
    int size3 = 3;

    Node* heap[3] = {
        server1[0],
        server2[0],
        server3[0]
    };

    int heapSize = 3;
    buildHeap(heap, heapSize);

    while (heapSize > 0) {
        Node* minNode = extractMin(heap, heapSize);
        cout << minNode->time << " ";

        int sid = minNode->serverID;
        int idx = minNode->indexInServer + 1;

        if (sid == 1 && idx < size1) {
            heap[heapSize++] = server1[idx];
        }
        else if (sid == 2 && idx < size2) {
            heap[heapSize++] = server2[idx];
        }
        else if (sid == 3 && idx < size3) {
            heap[heapSize++] = server3[idx];
        }

        buildHeap(heap, heapSize);
    }

    return 0;
}
