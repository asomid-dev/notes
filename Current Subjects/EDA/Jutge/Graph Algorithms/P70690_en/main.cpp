#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<char>> matrix;

bool treasureReachable(matrix& M, int x, int y){
    if (x >= M.size() || x < 0 || y >= M[0].size() || y < 0) return false;
    if (M[x][y] == 'X') return false;
    if (M[x][y] == 't') return true;
    if (M[x][y] == 'S') return false;
    M[x][y] = 'S';
    return treasureReachable(M, x+1, y) ||
           treasureReachable(M, x-1, y) ||
           treasureReachable(M, x, y+1) ||
           treasureReachable(M, x, y-1);
}

int main(){
    int n, m;
    cin >> n >> m;
    matrix M(n, vector<char>(m));
    char ch;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> ch;
            M[i][j] = ch;
        }
    }
    int x, y;
    cin >> x >> y;
    if (treasureReachable(M, x-1, y-1)){
        cout << "yes\n";
    } else{
        cout << "no\n";
    }
    return 0;
}
