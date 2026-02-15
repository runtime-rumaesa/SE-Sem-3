#include<iostream>
#include<cstring>
using namespace std;

int main(){
	int len;
	
	cout<<"Enter name length: ";
	cin>>len;
	
	char *ptr = new char[len];
	
	cout<<"Enter name: ";
	cin>>ptr;
	
	for(int i = 0; i < len; i++){
		cout<<ptr[i]<<endl;
	}
	return 0;
}
