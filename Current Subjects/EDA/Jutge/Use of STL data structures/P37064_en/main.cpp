#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main(){
    string word;
    priority_queue<string> max_heap; // SMALLER HALF
    priority_queue<string, vector<string>, greater<string>> min_heap; // LARGER HALF

    int n = 0;
    while (cin >> word && word != "END"){
        int median = (++n + 1)/2;

        if (max_heap.empty() || word <= max_heap.top()){
            max_heap.push(word);
        } else{
            min_heap.push(word);
        }

        while (max_heap.size() > median){
            min_heap.push(max_heap.top());
            max_heap.pop();
        }
        while(max_heap.size() < median){
            max_heap.push(min_heap.top());
            min_heap.pop();
        }

        cout << max_heap.top() << "\n";
    }
    return 0;
}
