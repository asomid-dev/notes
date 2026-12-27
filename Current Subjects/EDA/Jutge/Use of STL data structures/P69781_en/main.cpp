#include <iostream>
#include <unordered_map>
using namespace std;

int main(){
    int x, y, n;
    int MAX_VAL = 100000000;

    while (cin >> x >> y >> n){
        unordered_map<int, int> seen;

        int step = 0;
        bool found = false;

        while (!found){
            if (n > MAX_VAL){
                found = true;
                cout << n << "\n";
            } else if (seen.count(n)){
                found = true;
                cout << step - seen[n] + 1 << "\n";
            } else {
                step++;
                seen[n] = step;

                if (n % 2 == 0){ // EVEN
                    n = n/2 + x;
                } else {         // ODD
                    n = 3*n + y;
                }
            }
        }
    }
    return 0;
}
