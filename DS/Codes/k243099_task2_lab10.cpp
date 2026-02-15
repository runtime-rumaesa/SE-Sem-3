#include <iostream>
using namespace std;

int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return (2 * i) + 1; }
int rightChild(int i) { return (2 * i) + 2; }

void freqArr(int arr[], int freq[], int size){
    for(int i = 0; i < size; i++){
        freq[arr[i]]++;
    }
}

void maxHeapify(int heap[], int freq[], int size, int i){
    int largest = i;
    int left = leftChild(i);
    int right = rightChild(i);

    if(left < size){
        if(freq[heap[left]] > freq[heap[largest]] ||
           (freq[heap[left]] == freq[heap[largest]] && heap[left] > heap[largest]))
            largest = left;
    }
    if(right < size){
        if(freq[heap[right]] > freq[heap[largest]] ||
           (freq[heap[right]] == freq[heap[largest]] && heap[right] > heap[largest]))
            largest = right;
    }
    if(largest != i){
        swap(heap[largest], heap[i]);
        maxHeapify(heap, freq, size, largest);
    }
}

int main() {
    int array[] = {2, 1, 5, 7, 8, 6, 4, 5, 2, 1, 5, 7, 9, 0, 0, 8};
    int size = sizeof(array)/sizeof(array[0]);
    int freq[10] = {0};
    freqArr(array, freq, size);

    for(int i = 0; i < 10; i++)
        cout << freq[i] << " ";
    cout << endl;

    int heap[10];
    int s = 0;
    for(int i = 0; i < 10; i++)
        heap[s++] = i;

    for(int i = s/2 - 1; i >= 0; i--)
        maxHeapify(heap, freq, s, i);

    int k;
    cout << "Enter k: ";
    cin >> k;

    for(int i = 0; i < k; i++){
        cout << heap[0] << " ";
        heap[0] = heap[s-1];
        s--;
        maxHeapify(heap, freq, s, 0);
    }

    return 0;
}
