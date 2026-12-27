#include <iostream>
#include <string>
#include <set>
using namespace std;

struct CustomCompare {
    bool operator()(const std::string& a, const std::string& b) const {
        if (a.length() != b.length()) {
            return a.length() < b.length();
        }
        return a < b;
    }
};

void endGame(int game, set<string>& has, set<string, CustomCompare>& had){
    if (game > 1) cout << '\n';

    cout << "GAME #" << game << '\n';
    cout << "HAS:\n";
    for (auto it = has.begin(); it != has.end(); it++){
        cout << *it << '\n';
    }
    cout << "\nHAD:\n";
    for (auto it = had.begin(); it != had.end(); it++){
        cout << *it << '\n';
    }
    has.clear();
    had.clear();
}

int main(){
    string word;
    int game = 0;
    set<string> has;
    set<string, CustomCompare> had;

    bool endProgram = false;

    while (cin >> word && !endProgram){
        if (word == "END"){
            game++;
            endGame(game, has, had);
        } else if(word == "QUIT"){
            game++;
            endGame(game, has, had);
            endProgram = true;
        } else{
            if (has.count(word) == 0){
                has.insert(word);
                had.erase(word);
            } else{
                has.erase(word);
                had.insert(word);
            }
        }
    }

    return 0;
}
