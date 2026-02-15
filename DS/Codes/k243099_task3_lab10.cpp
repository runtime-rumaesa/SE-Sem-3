#include <iostream>
using namespace std;

int heap1[100], heap2[100], merged[200];
int size1 = 0, size2 = 0, mergedSize = 0;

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

void insertKey(int heap[], int &size, int k) {
    heap[size] = k;
    int i = size;
    size++;
    while (i != 0 && heap[parent(i)] > heap[i]) {
        swapVal(heap[i], heap[parent(i)]);
        i = parent(i);
    }
}

void buildMinHeap(int heap[], int size) {
    for (int i = size / 2 - 1; i >= 0; i--)
        minHeapify(heap, size, i);
}

int main() {
    int n1, n2, val;
    cin >> n1;
    for (int i = 0; i < n1; i++) {
        cin >> val;
        insertKey(heap1, size1, val);
    }

    cin >> n2;
    for (int i = 0; i < n2; i++) {
        cin >> val;
        insertKey(heap2, size2, val);
    }

    mergedSize = size1 + size2;
    for (int i = 0; i < size1; i++)
        merged[i] = heap1[i];
    for (int i = 0; i < size2; i++)
        merged[size1 + i] = heap2[i];

    buildMinHeap(merged, mergedSize);

    for (int i = 0; i < mergedSize; i++)
        cout << merged[i] << " ";

    return 0;
}
