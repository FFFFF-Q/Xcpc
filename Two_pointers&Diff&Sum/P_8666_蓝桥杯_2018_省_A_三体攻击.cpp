#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1e6 + 10;

struct Op{
    int la, ra, lb, rb, lc, rc, h;
};

int A, B, C, m, total;
Op Ops[10010];
int d[MAXN], diff[MAXN];

bool check(int k){
    fill (begin(diff), begin(diff)+total, 0);

    auto to_index = [&](int i, int j, int k){
        return ((i - 1)*B+(j - 1))*C+(k - 1)+1;
    };

    auto add_diff = [&](int i, int j, int k, int h){
        if(i >= 1 && i <= A && j >= 1 && j <= B && k >= 1 && k <= C){
            diff [to_index(i, j, k)] += h;
        }
    };

    for(int i = 1;i <= k;++ i){
        Op& temp = Ops[i];
        int la = temp.la, ra = temp.ra;
        int lb = temp.lb, rb = temp.rb;
        int lc = temp.lc, rc = temp.rc;
        int h = temp.h;

        add_diff(la, lb, lc, -h);
        add_diff(ra+1, lb, lc, h);
        add_diff(la, rb+1, lc, h);
        add_diff(la, lb, rc+1, h);

        add_diff(ra+1, rb+1, lc, -h);
        add_diff(ra+1, lb, rc+1, -h);
        add_diff(la, ra+1, rc+1, -h);
        add_diff(ra+1, rb+1, rc+1, h);
    }

    for(int i = 1;i <= A;++ i){
        for(int j = 1;j <= B;++ j){
            for(int k = 2;k <= C;++ k){
                diff[to_index(i, j, k)] += diff[to_index(i, j, k-1)];
            }
        }
    }

    for(int i = 1;i <= A;++ i)
        for(int k = 1;k <= C;++ k)
            for(int j = 2;j <= B;++ j)
                diff[to_index(i, j, k)] += diff[to_index(i, j-1, k)];

    
    for(int j = 1;j <= B;++ j)
        for(int k = 1;k <= C;++ k)
            for(int i = 2;i <= A;++ i)
                diff[to_index(i, j, k)] += diff[to_index(i-1, j, k)];

    for(int i = 1;i <= A;++ i)
        for(int k = 1;k <= C;++ k)
            for(int j = 1;j <= B;++ j)
                if (d[to_index(i, j, k)] + diff[to_index(i, j-1, k)] < 0) return false;

    return true;
}

int main(){
    cin >> A >> B >> C >> m;
    total = A*B*C;

    for(int i = 1;i <= total; ++ i){ 
    
        cin >> d[i];
        diff [i] = d[i] - d[i-1];
    }

    for(int i = 1;i <= m;++ i){
        Op& t = Ops[i];
        cin >> t.la >> t.ra >> t.lb >> t.rb >> t.lc >> t.rc >> t.h;
    }

    int l = 1, r = m;
    while(l < r){
        int mid = l + (r - l) / 2;
        if(check(mid)){
            l = mid + 1;
        }else{
            r = mid;
        }
    }

    cout << l << endl;
}