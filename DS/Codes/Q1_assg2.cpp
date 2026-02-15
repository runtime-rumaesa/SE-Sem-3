#include <iostream>
#include <utility>
using namespace std;

class heap {
public:
    int* arr;
    int size;
    int capacity;

    heap(int n) {
        size = 0;
        capacity = n;
        arr = new int[n];
    }

    int parent(int i) {
        return (i - 1) / 2;
    }

    int leftChild(int i) {
        return 2 * i + 1;
    }

    int rightChild(int i) {
        return 2 * i + 2;
    }

    void insert(int length) {
        if (size >= capacity) {
            cout << "Heap is full!" << endl;
            return;
        }

        arr[size] = length;
        int i = size;
        size++;

        while (i > 0 && arr[i] < arr[parent(i)]) {
            swap(arr[i], arr[parent(i)]);
            i = parent(i);
        }
    }

    void minHeapify(int i) {
        int smallest = i;
        int left = leftChild(i);
        int right = rightChild(i);

        if (left < size && arr[left] < arr[smallest])
            smallest = left;

        if (right < size && arr[right] < arr[smallest])
            smallest = right;

        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            minHeapify(smallest);
        }
    }

    int removeMin() {
        if (size == 0) {
            cout << "Heap is empty!" << endl;
            return -1;
        }

        if (size == 1) {
            size--;
            return arr[0];
        }

        int root = arr[0];
        arr[0] = arr[size - 1];
        size--;

        minHeapify(0);

        return root;
    }

    void buildHeap(int inputArr[], int n) {
        size = n;
        for (int i = 0; i < n; i++) arr[i] = inputArr[i];

        for (int i = n / 2 - 1; i >= 0; i--) {
            minHeapify(i);
        }
    }
};

int main() {
    int n;
    cout << "Enter number of lengths: ";
    cin >> n;

    int inputArr[n];
    cout << "Enter lengths: ";
    for (int j = 0; j < n; j++) {
        cin >> inputArr[j];
    }

    heap h(n);
    h.buildHeap(inputArr, n);

    int totalCost = 0;

    while (h.size > 1) {
        int first = h.removeMin();
        int second = h.removeMin();

        int sum = first + second;
        totalCost += sum;

        h.insert(sum);
    }

    cout << "Minimum total cost: " << totalCost;

    return 0;
}
