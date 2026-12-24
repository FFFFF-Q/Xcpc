#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 2e5 + 10;
int datas[MAXN];

int main(){
    int t = 0;
    cin >> t;

    while(t --){
        int n;
        vector<pair<int, int>>degs;
        cin >> n;

        for(int i = 0;i < n;++ i){
            cin >> datas[i];
        }

        for(int left = 0;left < n;++ left){
            int degs_len = 1;
            while(left < n-1 && datas[left] == datas[left+1]){ ++ left;degs_len += 1;}

            degs.push_back({datas[left], degs_len});
        }

        bool haslen2 = false;
        for(auto& x : degs){
            if(x.second >= 2){
                haslen2 = true;
                break;
            }
        }

        int ans = degs.size();

        if(ans == 1){
            cout << 1 << endl;
            continue;
        }

        if(!haslen2){
            cout << ans << endl;
            continue;
        }

        bool add2 = false;
        for(int i = 0;i < ans;++ i){
            if(i+1 < ans){
                if(degs[i].second >= 2 && degs[i+1].second >= 2 ){
                    add2 = true;
                    break;
                }
            }
        }
        bool add1 = false;
        if(!add2){
            for(int i = 0; i < ans; ++i){
            if(degs[i].second >= 2){
                if(i + 1 < ans){
                    if(i + 2 >= ans || degs[i+2].first != degs[i].first){
                        add1 = true;
                        break;
                    }
                }
                if(i - 1 >= 0){
                    if(i - 2 < 0 || degs[i-2].first != degs[i].first){
                        add1 = true;
                        break;
                    }
                }
            }
        }
        }else{
            cout << ans + 2 <<endl;
            continue;
        }

        cout << ans + (add1 ? 1 : 0) << endl;

    }
}