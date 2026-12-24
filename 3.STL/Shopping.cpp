#include <bits/stdc++.h>
using namespace std;

int main(){
    int m;string s;
    cin >> m;
    map<string, int>shops;
    for(int i = 0;i < m;++ i) cin >> s;

    int n;
    cin >> n;
    for(int i = 0;i < n;++ i){
        int rk = 0;
        for(int j = 0;j < m;++ j){    
            int pric;
            string s;
            cin >> pric >> s;
            shops[s] += pric;
        }
        
        
        int me = shops["memory"];
        for(auto& x : shops){
            if(x.second > me) ++ rk;
        }
        cout << rk+1 << endl;
        shops.clear();
    }
    
}