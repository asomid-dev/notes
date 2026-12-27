#include <iostream>
#include <vector>
using namespace std;

typedef vector< vector<int> > Matrix;


Matrix multMatrix(const Matrix& A, const Matrix& B, int m){
    return {
        {(A[0][0] * B[0][0] + A[0][1] * B[1][0]) % m, (A[0][0] * B[0][1] + A[0][1] * B[1][1]) % m},
        {(A[1][0] * B[0][0] + A[1][1] * B[1][0]) % m, (A[1][0] * B[0][1] + A[1][1] * B[1][1]) % m}
    };
}

Matrix quickExponentiation(long long n, const Matrix& M, int m){
    if (n == 0) return {{1, 0}, {0, 1}};
    if (n == 1) return {{M[0][0] % m, M[0][1] % m}, {M[1][0] % m, M[1][1] % m}};

    Matrix y = quickExponentiation(n/2, M, m);
    Matrix y2 = multMatrix(y, y, m);

    if (n % 2 == 0){
        return y2;
    }
    return multMatrix(y2, M, m);
}

int main(){
    long long n;
    int m;
    Matrix M = { {1, 1}, {1, 0} };
    while (cin >> n >> m){
        int res = quickExponentiation(n, M, m)[0][1]; // also on [1][0]
        cout << res << '\n';
    }

    return 0;
}
