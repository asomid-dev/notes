#include <iostream>
#include <queue>
using namespace std;

void readX(int &x){
    cin >> x;
}

void errorMessage(){
    cout << "error!" << endl;
}

int increases(int x, int a){
    return a + x;
}

int decreases(int x, int a){
    return a - x;
}


int main(){
    char ch;
    int x;
    priority_queue<int> h;

    while (cin >> ch){
        if (ch == 'S'){
            readX(x);
            h.push(x);
        } else if(ch == 'I'){
            readX(x);
            if (h.empty()){
                errorMessage();
            } else{
                int aux = increases(x, h.top());
                h.pop();
                h.push(aux);
            }
        } else if(ch == 'D'){
            readX(x);
            if (h.empty()){
                errorMessage();
            } else{
                int aux = decreases(x, h.top());
                h.pop();
                h.push(aux);
            }
        } else if(ch == 'A'){
            if (h.empty()){
                errorMessage();
            } else{
                cout << h.top() << endl;
            }
        } else if(ch == 'R'){
            if (h.empty()){
                errorMessage();
            } else{
                h.pop();
            }
        }

    }
}
