#include <iostream>
#include <vector>
using namespace std;

int point_finder(int a, int l, int r, const vector<int>& v){
    if (l > r) return -1;

    int m = l + (r - l) / 2;
    int x = v[m] + a;

    if (x == m + 1) {
        int left_res = point_finder(a, l, m - 1, v);
        return (left_res != -1) ? left_res : m + 1;
    }
    else if (x > m + 1) {
        return point_finder(a, l, m - 1, v);
    }
    return point_finder(a, m + 1, r, v);
}

int main(){
    int n, x, m;
    int sequences = 1;
    while (cin >> n){
        vector<int> S(n);
        for (int i = 0; i < n; i++){
            cin >> x;
            S[i] = x;
        }
        cin >> m;
        cout << "Sequence #" << sequences++ << '\n';
        for (int i = 0; i < m; i++){
            cin >> x;
            int pos = point_finder(x, 0, n - 1, S);
            if (pos == -1){
                cout << "no fixed point for " << x << '\n';
            } else{
                cout << "fixed point for " << x << ": " << pos << '\n';
            }
        }
        cout << '\n';
    }
    return 0;
}
