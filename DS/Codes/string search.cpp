#include <iostream>
#include<string>
#include<cmath>
#include<algorithm>
using namespace std;
int calculateHash(const string &str, int base, int length){
	int hash = 0;
	for(int i = 0; i < length; i++){
		hash += (str[i] - '0') * pow(base, length - i -1);
	}
	return hash;
}
void RabinKarp(const string &text, const string &pattern, int base){
	int n = text.length();
	int m = pattern.length();
	
	int patternHash = calculateHash(pattern, base, n);
	int textHash = calculateHash(text.substr(0,m), base, m);
	
	for(int i = 0; i <= n-m; i++){
		if(textHash == patternHash){
			if(text.substr(i,m) == patten){
				cout << "Pattern found at index "<< i <<endl;
			}
		}
		if(i < n-m){
			textHash = (textHash - (text[i]-'0')* pow(base, m-1)) * base + (text[i+m] - '0');
		}
	}
}
void preProcessBadChar(string pattern, int badChar[NO_OF_CHARS]){
	int m = pattern.length();
	fill(badChar, badChar + NO_OF_CHARS, -1);
	for(int i = 0; i < m; i++){
		badChar[(int)pattern[i]] = i;
	}  
}

void BoyreMoore(string text, string pattern){
	int n = text.length();
	int m = pattern.length();
	int badChar[NO_OF_CHARS];
	preProcessBadChar(pattern, badChar);
	
	int shift = 0;
	while(shift <= n-m){
		int j = m-1;
		
		while(j >= 0 && pattern[j] == text[j+shift]){
			j--
		}
		if(j < 0){
			cout << "Pattern found at index " << shift << endl;
			if(shift+m < n){
				shift += m - badChar[text[shift+m]];
			}else{
				shift++;
			}
		}else{
			shift += max(1, j-badChar[text[shift+j]]);
		}
	}
}














