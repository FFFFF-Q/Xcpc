#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    map<string, int>mp;
    int nums = 0;
    while(getline(cin, s)){     
        mp[s] ++;
        nums ++;   
    }
    for(auto& x:  mp){
        cout << x.first << ' ';
        printf("%.4f\n", 100*1.0*x.second/nums);
    }
}