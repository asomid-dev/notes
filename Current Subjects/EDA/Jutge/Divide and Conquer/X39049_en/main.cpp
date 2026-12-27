#include <iostream>
#include <vector>
using namespace std;

vector<int> multPermut(const vector<int>& a, const vector<int>& b){
    int n = a.size();
    vector<int> res(n);
    for (int i = 0; i < n; i++){
        res[i] = a[b[i]];
    }
    return res;
}

vector<int> expoPermut(const vector<int>& sigma, long long k){
    int n = sigma.size();
    if (k == 0){
        vector<int> identity(n);
        for (int i = 0; i < n; i++){
            identity[i] = i;
        }
        return identity;
    }
    vector<int> y = expoPermut(sigma, k/2);
    vector<int> y2 = multPermut(y, y);
    if (k % 2 == 0){
        return y2;
    }
    return multPermut(y2, sigma);
}

int main(){
    int n;
    while (cin >> n){
        vector<int> sigma(n);
        int x;
        for (int i = 0; i < n; i++){
            cin >> x;
            sigma[i] = x;
        }
        long long k;
        cin >> k;
        sigma = expoPermut(sigma, k);
        cout << sigma[0];
        for(int i = 1; i < n; i++){
            cout << ' ' << sigma[i];
        }
        cout << '\n';
    }

    return 0;
}
