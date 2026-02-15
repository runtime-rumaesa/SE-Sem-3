#include <iostream>
using namespace std;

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
	int deliveryTimes[] = {45, 23, 12, 67, 89, 5, 34, 78, 9, 56, 31, 18, 42, 61, 3, 27};
	int size = sizeof(deliveryTimes)/sizeof(deliveryTimes[0]);
    
    buildMinHeap(deliveryTimes, size);

    for (int i = 0; i < size; i++)
        cout << deliveryTimes[i] << " ";

    return 0;
}
