#include<iostream>
using namespace std;

int n = 10;
int table[10] = {0};

int hashFunction(int key){
	return key%n;
}

int insert(int key){
	int ind = hashFunction(key);
	if(table[ind] == key){
		return key;
	}else{
		table[ind] = key;
	}
	return 0;
}
int main(){
	int n = 10;
	int arr[n] = {14, 11, 2, 5, 7, 8, 9, 3, 5, 12, 6};
	
	for(int i = 0; i < n; i++){
		int val = insert(arr[i]);
		if(val != 0){
			cout << val << " is repeated" << endl;
		}
	}
	
	return 0;
}