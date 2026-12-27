#include <iostream>
#include <string>
#include <map>
using namespace std;

struct CustomCompare{
    string w;

    bool operator()(const string& a, const string& b) const{
        if (a.length() != b.length()){
            return a.length() < b.length();
        }

        string p = w.substr(0, a.length());

        if (a >= p && b < p){
            return true;
        }

        if (a < p && b >= p){
            return false;
        }

        return a < b;
    }
};

int main(){
    string w, opcode, s;

    CustomCompare comp;
    while (cin >> w){
        comp.w = w;
        int tickets = 0;
        int waiting = 0;
        map<string, int, CustomCompare> M(comp);

        bool finished = false;
        while (!finished && cin >> opcode){
            if (opcode == "S"){
                cin >> s;
                if (tickets > 0){
                    cout << s << '\n';
                    tickets--;
                } else {
                    M[s]++;
                    waiting++;
                }
            } else if (opcode == "T"){
                if (M.empty()){
                    tickets++;
                } else {
                    auto it = M.begin();
                    cout << it->first << '\n';
                    waiting--;
                    if (--(it->second) == 0){
                        M.erase(it);
                    }
                }
            } else if (opcode == "E"){
                cout << tickets << " ticket(s) left\n";
                cout << waiting << " supporter(s) with no ticket\n";
                cout << '\n';

                finished = true;
            }
        }
    }

    return 0;
}
