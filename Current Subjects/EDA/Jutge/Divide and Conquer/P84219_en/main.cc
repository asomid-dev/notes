#include <iostream>
#include <vector>
using namespace std;

int binarySearch(double x, int left, int right, const vector<double>& v, int ans){
    if (left > right) return ans;
    int mid = (left + right)/2;
    if (x < v[mid]) return binarySearch(x, left, mid - 1, v, ans);
    if (x > v[mid]) return binarySearch(x, mid + 1, right, v, ans);
    return binarySearch(x, left, mid-1, v, mid);
}

int first_occurrence(double x, const vector<double>& v){
    return binarySearch(x, 0, v.size()-1, v, -1);
}


int main() {
    int n;
    while (cin >> n) {
        vector<double> V(n);
        for (int i = 0; i < n; ++i) cin >> V[i];
        int t;
        cin >> t;
        while (t--) {
            double x;
            cin >> x;
            cout << first_occurrence(x, V) << endl;
        }
    }
}
