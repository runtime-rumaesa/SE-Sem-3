int parent(int i){
	return (i-1)/2;
}
int leftChild(int i){
	return 2i + 1;
}
int rightChild(int i){
	return 2i + 2;
}
void minHeapify(int heap[], int size, int i){
	int smallest = i;
	int left = leftChild(i);
	int right = rightChild(i);
	
	if(left < size && heap[left] < heap[smallest]){
		smallest = left;
	}
	if(right < size && heap[right] < heap[smallest]){
		smallest = right;
	}
	if(smallest != i){
		swap(heap[i], heap[smallest]);
		minHeapify(heap, size, smallest);
	}
}
void remove(int heap[], int size){
	if(size <= 0){
		cout << "Heap is empty" << endl;
		return;
	}
	if(size == 1){
		size--;
		return
	}
	heap[0] = heap[size-1];
	size--;
	minHeapify(heap, size, 0);
	
}
void insert(int heap[],int size, int key){
	heap[size] = key;
	size++;
	int i = size-1;
	
	while(i >= 0 && heap[i] < heap[parent(i)]){
		swap(heap[i], heap[parent(i)]);
		i = parent(i);
	}
}
void buildHeap(int arr[], int size){
	for(int i = size/2 - 1; i >= 0; i++){
		minHeapify(arr, size, i);
	}
}
void heapSort(int arr[], int size){
	buildHeap(arr, size);
	for(int i = size-1; i>=0; i--){
		swap(arr[0], arr[i]);
		minHeapify(arr, i, 0);
	}
}