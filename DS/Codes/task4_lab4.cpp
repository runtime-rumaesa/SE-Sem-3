#include <iostream>
using namespace std;

int binarySearch(int arr[], int n, int key){
    int low = 0, high = n-1;
    while(low <= high){
        int mid = (low + high) / 2;
        if(arr[mid] == key){
            return mid;
        } 
        else if(arr[mid] > key){
            high = mid - 1;  
        } 
        else {
            low = mid + 1;    
        }
    }
    return -1; 
}
void selectionSort(int arr[], int n){
	for(int i=0; i<n-1; i++){
		int min_index = i;
		for(int j = i+1; j < n; j++){
			if(arr[j] < arr[min_index]){
				min_index = j;
			}
		}
		int temp = arr[i];
		arr[i] = arr[min_index];
		arr[min_index] = temp;
	}
}

int main() {
    int scores[] = {72, 85, 90, 67, 88, 95, 76};
    int n = sizeof(scores) / sizeof(scores[0]);

    selectionSort(scores, n);  

    cout << "Sorted Scores: ";
    for (int i = 0; i < n; i++) {
        cout << scores[i] << " ";
    }
    cout << endl;

    int key;
    cout << "Enter score to check admission: ";
    cin >> key;

    int pos = binarySearch(scores, n, key);

    if (pos == -1)
        cout << "Not Admitted" << endl;
    else
        cout << "Admitted" << endl;

    return 0;
}
