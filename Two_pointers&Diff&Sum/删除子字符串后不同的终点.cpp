#include <iostream>
#include <bits/stdc++.h>

using namespace std;

int Factorial(int n, int m ){
        if(m == 0) return 0;
        if(m == 1) return n;
        int sum = n;
        for(int i = n-1;i >= m;-- i){
            sum *= i;
        }
        return sum;
    }

int distinctPoints(string s, int k) {
        unordered_map<int, int>times(4);
        int n = s.size();
        int more = 0;
        for(int i = 0;i < k;++ i){
            ++ times[s[i]];
        }

        int ans = Factorial(n, k)/Factorial(k, 1);

        cout << ans << endl;
        
        for(int i = k;i < n;++ i){
            if(times[s[i]] + 1 > 1){
                ++ more;
                continue;
            }


        }
        cout << ans - more;
    }

int main(){
    
distinctPoints("UUU", 2);
    
}