#include <iostream>
using namespace std;

#define N 5 
void print(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << sol[i][j] << " ";
        }
        cout << endl;
    }
}
bool isSafeFox(char arr[N][N], int x, int y, int &gems) {
	if (x >= 0 && y >= 0 && x < N && y < N) {
		if(arr[x][y] == 'T') return false;
		if(arr[x][y] == 'G' && solF[x][y] == 0) gems++;
		return true; 
	}
	return false;
}
bool isSafeSquirrel(char arr[N][N], int x, int y, int &acorns){
	if (x >= 0 && y >= 0 && x < N && y < N) {
		if(arr[x][y] == 'T') return false;
		if(arr[x][y] == 'A') acorns++;
		return true; 
	}
	return false;
}
bool solveFox(char arr[N][N], int x, int y, int &gems, int[N][N] solF){
	if(gems == 6){
		return true;
	}
	if(isSafe(arr, x, y)){
		
	}
}
int main(){ 
	return 0;
}