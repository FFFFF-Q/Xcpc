#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1e5 + 10;
int datas[MAXN];
int front_1[MAXN];

int main(){
    int n;
    int sum = 0, ans = 0;
    cin >> n;

    unordered_map<int, int>fir_pos;
    fir_pos[0] = 0;

    for(int i = 0;i < n;++ i){
        int temp = 0;
        cin >> temp;

        if(temp == 0) sum -= 1;
        else sum += 1;

        if(fir_pos.count(sum)){
            ans = max(ans, i - fir_pos[sum] + 1);
        }else{
            fir_pos[sum] = i+1;
        }
    }

    cout << ans << endl;

}