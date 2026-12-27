#include <iostream>
#include <iterator>
#include <map>
#include <iomanip>
using namespace std;

int main(){
    cout << fixed << setprecision(4);
    double n = 0;
    double avg_aux = 0;
    map<int, int> M;

    string opcode;
    int x;

    while (cin >> opcode){
        if (opcode == "number"){
            cin >> x;
            M[x]++;
            n++;
            avg_aux += x;
        } else if(opcode == "delete" && n > 0){
            auto it = M.begin();
            it->second--;
            avg_aux -= it->first;
            n--;
            if (it->second == 0){
                M.erase(it);
            }
        }
        if (M.empty()){
            cout << "no elements\n";
        } else{
            auto it1 = M.begin();
            auto it2 = M.rbegin();
            cout << "minimum: " << it1->first << ", maximum: " << it2->first << ", average: " << avg_aux/n << "\n";
        }

    }

    return 0;
}
