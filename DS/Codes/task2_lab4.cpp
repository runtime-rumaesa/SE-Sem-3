#include <iostream>
using namespace std;

void insertionSort(float arr[], int n){
	for(int i=1; i<n; i++){
		float key = arr[i];
		int j = i-1;
		while(j >= 0 && arr[j] > key){
			arr[j+1] = arr[j];
			j--;
		}
		arr[j+1] = key;
	}
}
int interpolationSearch(float arr[], int n, float key){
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

int main() {
    int n;
    cout << "Enter number of players: ";
    cin >> n;

    float averages[n];
    cout << "Enter batting averages:\n";
    for (int i = 0; i < n; i++) {
        cin >> averages[i];
    }

    insertionSort(averages, n);

    cout << "\nSorted batting averages: ";
    for (int i = 0; i < n; i++) {
        cout << averages[i] << " ";
    }
    cout << endl;

    float key;
    cout << "\nEnter average to search: ";
    cin >> key;

    int pos = interpolationSearch(averages, n, key);
    if (pos == -1) {
        cout << "No player with average " << key << " found.\n";
    } else {
        cout << "Player(s) with average " << key << " found at position(s): ";
        int left = pos;
        while (left >= 0 && averages[left] == key) left--;
        int right = pos;
        while (right < n && averages[right] == key) right++;
        for (int i = left + 1; i < right; i++) {
            cout << i << " ";  
        }
        cout << endl;
    }
    return 0;
}
