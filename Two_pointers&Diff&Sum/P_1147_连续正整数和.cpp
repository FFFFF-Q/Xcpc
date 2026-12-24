#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 2e6 + 10;

int main(){
    int m = 0;
    unordered_map<int, int>front;
    cin >> m;

    int sum = 0;
    front[1] = 0;
    for(int i = 1;i < m;++ i){
        sum += i;

        if(front.count(sum-m)){
            cout << front[sum-m] << ' ' << i <<endl;
        }
        
        front[sum] = i + 1;
        
    }   
}