#include <iostream>
using namespace std;

long long quickExponentiation(long long x, long long n, long long m){
    if (n == 0) return 1 % m;
    long long y = quickExponentiation(x, n/2, m);
    if (n % 2 == 0) return (y * y) % m;
    return (y * y * x) % m;
}

int main(){
    long long n, k, m;
    while (cin >> n >> k >> m){
        cout << quickExponentiation(n, k, m) << '\n';
    }

    return 0;
}
