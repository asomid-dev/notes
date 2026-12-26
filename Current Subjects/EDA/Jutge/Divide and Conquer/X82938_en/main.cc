#include <iostream>
#include <vector>
using namespace std;

int find_peak(const vector<int>& v, int l, int r) {
    while (l < r) {
        int mid = (l + r) / 2;
        if (v[mid] < v[mid + 1]) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}

bool binary_search_asc(int x, const vector<int>& v, int l, int r){
    if (l > r) return false;
    int mid = (r + l)/2;
    if (v[mid] > x) return binary_search_asc(x, v, l, mid - 1);
    if (v[mid] < x) return binary_search_asc(x, v, mid + 1, r);
    return true;
}

bool binary_search_desc(int x, const vector<int>& v, int l, int r){
    if (l > r) return false;
    int mid = (r + l)/2;
    if (v[mid] < x) return binary_search_desc(x, v, l, mid-1);
    if (v[mid] > x) return binary_search_desc(x, v, mid+1, r);
    return true;
}

bool search(int x, const vector<int>& v){
    if (v.size() < 1){
        return false;
    }
    int peak = find_peak(v, 0, v.size()-1);
    return binary_search_asc(x, v, 0, peak) || binary_search_desc(x, v, peak+1, v.size()-1);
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
