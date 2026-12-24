#include <bits/stdc++.h>
using namespace std;

int n, tot;
int col[13], ans[13];

bool check(int c, int r){
    for(int i = 1;i < r; ++ i){
        if(col[i] == c || abs(r - i) == abs(col[i] - c))
        return false;
    }

    return true;
}

void dfs(int r){
    if(r == n+1){
        tot ++;
        return;
    
    }

    for(int c = 1;c <= n;++ c){
        if(check(c, r)){
            col[r] = c;
            dfs(r+1);
        }    
    }

}

int main() {

    for(n = 1; n <= 10;++ n){
        memset(col, 0, sizeof(col));
        tot = 0;

        dfs(1);
        ans[n] = tot;
    }

    while(cin >> n){
        if(n == 0) return 0;
        
        cout << ans[n] << endl;
    }

} 