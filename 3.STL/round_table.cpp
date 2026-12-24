#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    while(cin >> n >> m){
        vector<int>peos(2*n+1);

        for(int i = 1;i <= 2*n;++ i) peos[i] = i;

        int cnt_n = 0;
        for(int i = 1;i <= n;++ i){
            cnt_n = (cnt_n + m-1) % (peos.size()-1);
            peos.erase(peos.begin() + 1 + cnt_n);

        }

        int pos = 1;
        for(int i = 1;i <= 2*n;++ i){
            if(i%50 == 0) cout << endl;
            if(pos <= n && peos[pos] == i){
                ++ pos;
                cout << "G";
            }else{
                cout << "B";
            }
        }

        cout << endl << endl;
    }

}