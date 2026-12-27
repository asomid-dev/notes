#include <iostream>
#include <vector>
using namespace std;

int find_split_index(const vector<int>& v, int left, int right, int j) {
    if (left > right) return j;

        int mid = left + (right - left) / 2;

        if (v[mid] >= v[0]) {
            return find_split_index(v, mid + 1, right, mid);
        }
        return find_split_index(v, left, mid - 1, j);
}

int binary_search(int x, const vector<int>& v, int l, int r){
    if (l > r) return -1;

    int mid = (l + r) / 2;

    if (v[mid] < x) return binary_search(x, v, mid + 1, r);
    if (v[mid] > x) return binary_search(x, v, l, mid - 1);
    return mid;
}

bool search(int x, const vector<int>& v){
    if (v.empty()) return false;
    if (v[0] <= v[v.size() - 1]) return false;

    int j = find_split_index(v, 0, v.size() - 2, 0);

    if (x >= v[0]) return binary_search(x, v, 0, j) != -1;
    else return binary_search(x, v, j + 1, v.size() - 1) != -1;
}


int main() {
    int n;
    while (cin >> n) {
        vector<int> V(n);
        for (int i = 0; i < n; ++i) cin >> V[i];
        int m;
        cin >> m;
        while (m--) {
          int x;
          cin >> x;
          cout << ' ' << search(x, V);
        }
        cout << endl;
    }
}
