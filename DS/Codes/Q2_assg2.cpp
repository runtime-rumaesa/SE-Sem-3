#include<iostream>
#include <string>
using namespace std;

int main(){
	string s1, s2;
	cout << "Enter string 1: ";
	cin >> s1;
	cout << "Enter string 2: ";
	cin >> s2;
	
	int map1[26];
	int map2[26];
	for(int i =0; i < 26; i++){
		map1[i] = -1;
		map2[i] = -1;
	}
	for(int i = 0; i < s1.length(); i++){
		char c1 = s1[i];
		char c2 = s2[i];
		
		int i1 = c1-'a';
		int i2 = c2-'a';
		
		if(map1[i1] == -1){
			map1[i1] = i2;
		}else{
			if(map1[i1] != i2){
				cout << "Mapping mismatch" << endl;
				return 0;
			}
		}
		if(map2[i2] == -1){
			map2[i2] = i1;
		}else{
			if(map2[i2] != i1){
				cout << "Mapping mismatch" << endl;
				return 0;
			}
		}
	}
	cout << "Isomorphic!" << endl;
	return 0;
}