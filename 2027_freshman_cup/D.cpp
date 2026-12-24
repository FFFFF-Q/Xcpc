#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;
    while(t --){
        int n;
        cin >> n;
        bool ans = false;
        int a = 0, b = 9;
        for(int i = 0;i < n;++ i){
            int cur;
            cin >> cur;
            if(i == 0){a = cur;continue;}
            if(i == 1){b = cur;continue;}

            if(!ans){
                if(((a+1) == b && (cur-1) == b) || (a-1) == b && (cur+1) == b ){
                    ans = true;
                }
            }
            a = b;
            b = cur;
            
        }
        if(ans) cout << "yes" << endl;
        else cout << "no" << endl;
    }
}