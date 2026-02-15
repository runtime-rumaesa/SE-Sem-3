#include<iostream>
using namespace std;
//Merge Sort
void merge(int arr[],int l,int mid,int r){
	int l1=mid-l+1;
	int l2=r-mid;
	int a[l1];
	int b[l2];
	
	for(int i=0;i<l1;i++){
		a[i]=arr[i+l];
	}
	for(int i=0;i<l2;i++){
		b[i]=arr[mid+1+i];
	}
	
	int i=0,j=0,k=l;
	while(i<l1 && j<l2){
		if(a[i]<=b[j]){
			arr[k]=a[i];
			i++;
			k++;
		}
		else{
			arr[k]=b[j];
			k++;
			j++;
		}
	}
	while(i<l1){
		arr[k++]=a[i++];
	}
	while(j<l2){
		arr[k++]=b[j++];
	}
}

void mergeSort(int arr[],int l,int r){
	if(l<r){
		int mid=(l+r)/2;
		mergeSort(arr,l,mid);
		mergeSort(arr,mid+1,r);
		
		merge(arr,l,mid,r);
	}
}

//Quick Sort

int partition(int arr[],int l,int r){
	int pivot=arr[r];
	int i=l-1;
	
	for(int j=l;j<r;j++){
		if(arr[j]<pivot){
			i++;
			swap(arr[i],arr[j]);
		}
	}
	swap(arr[i],arr[r]);
	return i;
}

void QuickSort(int arr[],int l,int r){
	if(l<r){
		int pivot=partition(arr,l,r);
		QuickSort(arr,l,pivot-1);
		QuickSort(arr,pivot+1,r);
	}
}

//Radix Sort

int max(int arr[], int n){
	int m = arr[i];
	for(int i = 1; i<n;i++){
		if(arr[i]>m){
			m = arr[i];
		}
	}
	return m;
}
void countSort(int arr[], int n, int exp){
	int output[n];
	int count[10]= {0};
	
	for(int i = 0; i< n; i++){
		count[(arr[i]/exp)%10]++;
	}
	for(int i = 1; i < n; i++){
		count[i] +=count[i-1];
	}
	for(int i = n-1; i >=0; i--){
		int digit = (arr[i]/exp)%10;
		output[count[digit] - 1] = arr[i];
		count[digit]--;
	}
	for(int i = 0; i <n; i++){ //copy output into arr
		
	}
	
}


void radixSort(int arr[], int n){
	int m = max(arr, n);
	for(int exp =1; exp/m > 0; exp*=10){
		countingSort(arr, n , exp);
	}
}


================
void merge(int arr[], int l, int mid, int r){
	int n1 = mid - left +1;
	int n2 = r - mid;
	int L[n1], R[n2];
	
	for(int i = 0; i < n1; i++){
		L[i] = arr[l+i];
	}
	for(int i = 0; i < n1; i++){
		R[i] = arr[mid+ 1 +i];
	}
	
	int i = 0, j =0, k =l;
	while(i < n1 && j < n2){
		if(L[i] < R[j]){
			arr[k++] = L[i++];
		}else{
			arr[k++] = R[j++];
		}
	}
	
	while(i < n1){
		arr[k++] = L[i++];
	}
	while(i < n2){
		arr[k++] = R[i++];
	}
	
}
void mergeSort(int arr[], int l, int r){
	if(l < r){
		int mid = (l+r)/2;
		mergeSort(arr, l, mid);
		mergeSort(arr, mid +1, r);
		merge(arr, l, mid, r);
	}
}















