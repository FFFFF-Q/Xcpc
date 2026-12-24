#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    map<int, int> diff;
    cin >> n;

    for(int i = 0;i < n;++ i){
        int l, r;
        cin >> l >> r;

        diff[l] ++ ;
        diff[r] --;
    }

    int cur = 0;
    int last = 0;
    int ansmilk = 0;
    int ansidle = 0;
    bool start = false;

    for(auto& [pos, delta] : diff){
        bool oldstate = cur > 0;
        
        cur += delta;

        bool newstate = cur > 0;

        if(oldstate != newstate){
            if(start){
                int len = pos - last;
            
                if(oldstate){
                    ansmilk = max(ansmilk, len);
                }else{
                    ansidle = max(ansidle, len);
                }
            }else{
                start = true;
            }

            last = pos;
        }
    }

    cout << ansmilk << ' ' << ansidle;

}