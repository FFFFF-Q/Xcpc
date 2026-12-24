#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 3e5 + 10;
int datas[MAXN];

int main(){
    int t = 0;
    cin >> t;

    while(t --){
        int n, k;
        int max_len = 1;
        cin >> n >> k;
        vector<int>freq(n + 1, 0);

        for(int i = 0;i < n;++ i) cin >> datas[i];

        for(int left = 0;left < n;++ left){
            int cnt = 1;
            while(left+1 < n && datas[left] == datas[left+1]){
                ++ cnt;
                ++ left;
                max_len = max(max_len, cnt);
            }

            freq[cnt] ++;
        }

        int ans = 0;
        int m = 0;
        long long s = 0;
        for(int v = max_len;v >= 1;-- v){
            if(freq[v] == 0) continue;
            m += freq[v];
            s += 1LL * v * freq[v];

            if((k-s)%m == 0){
                long long delta = (k-s)/m;

                if(delta + v >= 1 ){
                    ans ++;
                }
            }
        }

        cout << ans << endl;


    }

}