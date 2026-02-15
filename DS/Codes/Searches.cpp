#include <iostream>
using namespace std;

bool linearSearch(int data, int arr[], int n) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == data) {
            cout << data << " found at index " << i << endl;
            return true;
        }
    }
    return false;
}

int binarySearch(int data, int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (data == arr[mid]) {
            return mid;
        } else if (data < arr[mid]) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}
int interpolationSearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high && key >= arr[low] && key <= arr[high]) {
        if (low == high) {
            if (arr[low] == key) return low;
            return -1;
        }

        int pos = low + ((key - arr[low]) * (high - low)) / 
                        (arr[high] - arr[low]);

        if (arr[pos] == key)
            return pos;

        if (arr[pos] < key)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}

int main() {
    int arr[] = {5, 2, 9, 1, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    int key;
    cout << "Enter value to search: ";
    cin >> key;

    if (!linearSearch(key, arr, n))
        cout << "Element not found (linear search)" << endl;

    int result = binarySearch(key, arr, n);
    if (result != -1)
        cout << key << " found at index " << result << " (binary search)" << endl;
    else
        cout << "Element not found (binary search)" << endl;

    return 0;
}
