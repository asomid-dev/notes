#include <vector>
#include <iostream>
using namespace std;

int first_occ(double x, const vector<double>& v, int l, int r) {
    if (l > r) return -1;
    int mid = l + (r - l) / 2;

    // if we hit x, keep looking left to get the first occurrence
    if (v[mid] == x) {
        int left_hit = first_occ(x, v, l, mid - 1);
        return (left_hit != -1) ? left_hit : mid;
    }

    // v[mid] > x: normal left search, only check mid+1 in case of the cliff
    if (v[mid] > x) {
        int left_hit = first_occ(x, v, l, mid - 1);
        if (left_hit != -1) return left_hit;
        if (mid + 1 <= r && v[mid + 1] == x) return mid + 1;
        return -1;
    }

    // v[mid] < x: check mid-1 for the cliff, otherwise go right
    if (mid - 1 >= l && v[mid - 1] == x) {
        int left_hit = first_occ(x, v, l, mid - 2);
        return (left_hit != -1) ? left_hit : mid - 1;
    }
    return first_occ(x, v, mid + 1, r);
}

int first_occurrence(double x, const vector<double>& v) {
    if (v.empty()) return -1;
    return first_occ(x, v, 0, v.size() - 1);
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
