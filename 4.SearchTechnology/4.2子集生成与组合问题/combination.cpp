#include <bits/stdc++.h>
using namespace std;

int main(){
    int datas[] = {1, 2, 3 , 4, 5};
    int m = 3;
    int n = size(datas);
    for(int i = 0;i < (1 << size(datas));++ i){
        int kk = i;
        int num = 0;
        while(kk){
            num++;
            kk = kk &(kk-1);
        }

        if(num == m){
            for(int j = 0;j < n;++ j){
                if(i & (1 << j)){
                    cout << datas[j] << ' ';
                }
            }
            cout << '\n';
            
        }
        
    }
}
