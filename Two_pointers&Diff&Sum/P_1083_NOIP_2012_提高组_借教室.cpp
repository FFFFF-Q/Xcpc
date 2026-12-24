#include <bits/stdc++.h>
using namespace std;

int n, m;
static const int MAXN = 1e6 + 10;
long long diff[MAXN];
int r[MAXN], d[MAXN], s[MAXN], t[MAXN];

bool check(int k){
    memset(diff, 0, sizeof(long long) * (n + 2));
    
    for(int i = 1;i <= k;++ i){
        diff[s[i]] += d[i];
        diff[t[i] + 1] -= d[i];
    }

    long long sum = 0;
    for(int i = 1;i <= n;++ i){
        sum += diff[i];

        if(sum > r[i]) return false;
    }

    return true;
}

int main(){
    cin >> n >> m;

    for(int i = 1;i <= n;++ i){
        cin >> r[i];
    }

    for(int i = 1;i <= m;++ i){
        cin >> d[i] >> s[i] >> t[i];
    }

    if(check(m)){
        cout << 0;
        return 0;
    }

    int left = 1, right = m;
    while(left < right){
        int mid = left + (right - left) / 2;

        if(check(mid)){
            left = mid + 1;
        }else{
            right = mid;
        }
    }

    cout << -1 << '\n' << left;

}