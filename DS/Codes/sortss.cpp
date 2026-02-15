
void bubbleSort(int arr[], int n){
	for(int i = 0; i < n-1; i++){
		for(int j = 0; j < n-i-1; j++){
			if(arr[j] > arr[j+1]){
				swap(arr[j], arr[j+1]);
			}
		}
	}
}
void selectionSort(int arr[], int n){
	for(int i = 0; i < n; i++){
		int min_ind = i;
		
		for(int j = 1; j < n; j++){
			if(arr[j] < arr[min_ind]){
				min_ind = j;
			}
		}
		swap(arr[i], arr[min_ind]);
	}
}
void insertionSort(int arr[], int n){
	for(int i = 1; i < n; i++){
		int key = arr[i];
		int j = i-1;
		
		while(j >= 0 && arr[j]>key){
			arr[j+1]= arr[j];
			j--;
		}
		arr[j+1] = key;
	}
}
void combSort(int arr[], int n){
	bool swapped = true;
	int gap = n;
	while(swapped || gap != 1){
		gap = gap/1.3;
		if(gap < 1){
			gap = 1;
		}
		swapped = false;
		for(i = 0; i + gap < n; i++){
			if(arr[i] > arr[i+gap]){
				swap(arr[i], arr[i+gap]);
				swapped = true;
			}
		}
	}
}









