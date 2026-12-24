#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    while(cin >> n >> m){
        vector<int>peos;

        for(int i = 0;i < 2*n;++ i) peos.push_back(i);

        int j = 0;
        for(int i = 0;i < n;++ i){
            j += m - 1;
            j %= peos.size();
            peos.erase(peos.begin() + j);
        }

        j = 0;
        for(int i = 0;i < 2*n;++ i){
            if(i && !(i%50)) cout << endl;
            if(j < n && peos[j] == i){ 
                cout << "G";
                j++;
            }
            else{
                cout << "B";
            }
        }

        cout << endl << endl;
    }
}