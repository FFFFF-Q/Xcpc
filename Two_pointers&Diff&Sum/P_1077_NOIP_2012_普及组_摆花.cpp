#include <bits/stdc++.h>
using namespace std;

static const int MOD = 7 + 1e6;
int dp[110][110];
int datas[110];

int main(){
    int n, m;
    cin >> n >> m;

    for(int i = 1;i <= n;++ i) cin >> datas[i];

    dp[0][0] = 1;
    for(int i = 1;i <= n; ++ i){
        for(int j = 0;j <= m; ++ j){
            for(int k = 0;k <= min(j, datas[i]);++ k){
                dp[i][j] = (dp[i][j] + dp[i-1][j-k]) % MOD;
            }
        }
    }

    cout << dp[n][m];
    
}