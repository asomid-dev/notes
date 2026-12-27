#include <iostream>
#include <map>
using namespace std;

int main(){
    string name, op;
    int earnings;
    map<string, int> M;
    while (cin >> name){
        cin >> op;

        auto it = M.find(name);
        if (op == "enters"){
            if (it == M.end()){
                M[name] = 0;
            } else{
                cout << name << " is already in the casino" << endl;
            }
        } else if(op == "wins"){
            cin >> earnings;
            if (it != M.end()){
                it->second += earnings;
            } else{
                cout << name << " is not in the casino" << endl;
            }
        } else if(op == "leaves"){
            if (it != M.end()){
                cout << it->first << " has won " << it->second << endl;
                M.erase(it);
            } else{
                cout << name << " is not in the casino" << endl;
            }
        }
    }

    cout << "----------" << endl;
    for (auto [key,value] : M){
        cout << key << " is winning " << value << endl;
    }

}
