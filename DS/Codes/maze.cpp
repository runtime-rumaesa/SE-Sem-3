#include <iostream>
using namespace std;
#define N 6

void print(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << sol[i][j] << " ";
        }
        cout << endl;
    }
}

bool isSafe(char arr[N][N], int x, int y) {
    if (x >= 0 && y >= 0 && x < N && y < N) {
        return (arr[x][y] == 'D' || arr[x][y] == 'H' || arr[x][y] == 'S');
    }
    return false;
}

bool findSol(char arr[N][N], int x, int y, int sol[N][N]) {
    if (x == N - 1 && y == N - 1 && arr[x][y] == 'H') {
        sol[x][y] = 1;
        return true;
    }
    if (isSafe(arr, x, y)) {
        sol[x][y] = 1;

        if (findSol(arr, x, y + 1, sol)) return true;
        if (findSol(arr, x + 1, y, sol)) return true;
        if (findSol(arr, x, y - 1, sol)) return true;
        if (findSol(arr, x - 1, y, sol)) return true;

        sol[x][y] = 0;
        return false;
    }
    return false;
}

int solve(char arr[N][N]) {
    int sol[N][N] = {0};
    if (!findSol(arr, 0, 0, sol)) {
        cout << "No solution exists" << endl;
        return false;
    }
    cout << "Solution Path (1 means taken): " << endl;
    print(sol);
    return true;
}

int main() {
    char maze[N][N] = {
        {'D', 'S', 'S', 'F', 'D', 'F'},
        {'S', 'S', 'S', 'F', 'S', 'D'},
        {'S', 'D', 'S', 'S', 'S', 'F'},
        {'S', 'S', 'S', 'D', 'S', 'F'},
        {'S', 'F', 'S', 'S', 'S', 'S'},
        {'S', 'S', 'S', 'S', 'S', 'H'}
    };
    solve(maze);
    return 0;
}
