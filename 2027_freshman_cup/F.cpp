#include <bits/stdc++.h>
using namespace std;

int main(){
    int m, n;
    cin >> m >> n;

    int cost = 0, mon = 64 * m;
    for(int i = 0;i < n;++ i){
        int nums, prices;
        cin >> nums >> prices;
        cost += nums*prices;
    }
    int beads; cin >> beads;
    cout << ((mon-cost) > 0 ? (mon-cost)/beads : 0)<< endl;
}