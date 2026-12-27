#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef vector<vector<char>> matrixC;
typedef vector<vector<int>> matrixI;

// cost: T(n,m) = C1(n*m) + C2; C1 = 1(n*m), C2 = O(1) -> T(n,m) € O(n*m)
// C1: all the elements in the matrix
// C2: read matrix position
int searchDistance(matrixC& M, int start_x, int start_y){
    queue<pair<int, int>> Q;

    int n = M.size();
    int m = M[0].size();
    matrixI dist(n, vector<int>(m, -1));

    Q.push({start_x, start_y});
    dist[start_x][start_y] = 0;

    vector<int> moveX = {-1, 1, 0, 0};
    vector<int> moveY = {0, 0, -1, 1};

    int min_steps = -1;

    // BFS Algorithm
    while (!Q.empty()){
        int x = Q.front().first;
        int y = Q.front().second;
        Q.pop();

        if (M[x][y] == 't'){
            return dist[x][y];
        }

        for (int i = 0; i < 4; i++){
            int nx = x + moveX[i];
            int ny = y + moveY[i];

            if (nx >= 0 && nx < n && ny >= 0 && ny < m){
                if (M[nx][ny] != 'X' && dist[nx][ny] == -1){
                    dist[nx][ny] = dist[x][y] + 1;
                    Q.push({nx, ny});
                }
            }
        }
    }
    return -1;
}

int main(){
    int n, m;
    cin >> n >> m;

    matrixC M(n, vector<char>(m));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> M[i][j];
        }
    }

    int x, y;
    cin >> x >> y;

    int min_steps = searchDistance(M, x - 1, y - 1);
    if (min_steps != -1){
        cout << "minimum distance: " << min_steps << '\n';
    } else {
        cout << "no treasure can be reached\n";
    }

    return 0;
}
