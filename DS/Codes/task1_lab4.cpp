#include<iostream>
using namespace std;

void bubbleSort(int arr[], int n){
    for(int i = 0; i < n-1; i++){
        for(int j = 0; j < n-i-1; j++){
            if(arr[j] > arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int interpolationSearch(int arr[], int n, int key){
    int low = 0, high = n-1;
    while(low <= high && key >= arr[low] && key <= arr[high]){
        if(low == high){
            if(arr[low] == key) return low;
            return -1;
        }
        int pos = low + ((key - arr[low]) * (high - low)) / 
                         (arr[high] - arr[low]);
        if(arr[pos] == key)
            return pos;
        if(arr[pos] < key)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}

int main(){
    int songs[] = {350, 190, 125, 140, 126, 139, 125};
    int n = sizeof(songs)/sizeof(songs[0]);
    bubbleSort(songs, n);

    cout << "Sorted playlist: ";
    for(int i = 0; i < n; i++){
        cout << songs[i] << " ";
    }
    cout << endl;

    int key;
    cout << "Enter duration to search: ";
    cin >> key;

    int pos = interpolationSearch(songs, n, key);

    if(pos == -1){
        cout << "Song not found" << endl;
    } else {
        cout << "Song found at position(s): ";
        int left = pos;
        while(left >= 0 && songs[left] == key) left--;
        int right = pos;
        while(right < n && songs[right] == key) right++;
        for(int i = left+1; i < right; i++){
            cout << i << " ";
        }
        cout << endl;
    }

    return 0;
}
