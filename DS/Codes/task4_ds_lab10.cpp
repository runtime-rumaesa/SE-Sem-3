#include <iostream>
using namespace std;

int heap1[100];
int size1 = 0;

int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return (2 * i) + 1; }
int rightChild(int i) { return (2 * i) + 2; }

void swapVal(int &a, int &b) {
    int t = a; a = b; b = t;
}

void minHeapify(int heap[], int size, int i) {
    int smallest = i;
    int left = leftChild(i);
    int right = rightChild(i);
    if (left < size && heap[left] < heap[smallest])
        smallest = left;
    if (right < size && heap[right] < heap[smallest])
        smallest = right;
    if (smallest != i) {
        swapVal(heap[i], heap[smallest]);
        minHeapify(heap, size, smallest);
    }
}

void buildMinHeap(int heap[], int size) {
    for (int i = size / 2 - 1; i >= 0; i--)
        minHeapify(heap, size, i);
}

int main() {
    int n1;
    cout << "Enter size of max heap: ";
    cin >> n1;

    for (int i = 0; i < n1; i++)
        cin >> heap1[i];

    size1 = n1;

    buildMinHeap(heap1, size1);

    for (int i = 0; i < size1; i++)
        cout << heap1[i] << " ";

    return 0;
}
