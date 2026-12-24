#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100010;

long long Add[MAXN << 2];
long long Sum[MAXN << 2];
int n, m;

int Tree[4*MAXN];

void pushUp(int u){
    Sum[u] = Sum[u << 1] + Sum[u << 1 | 1];
}

void pushDown(int u, int m){
    long long c = Add[u];
    if(c){
        Add[u << 1] += c;
        Add[u << 1 | 1] += c;
        Sum[u << 1] +=  (m - (m >> 1)) * c;
        Sum[u << 1 | 1] += (m >> 1) * c;
        Add[u] = 0;
    }
}

void buildTree(int u, int l, int r){
    Add[u] = 0;
    if(l == r){
        cin >> Sum[u];
        return;
       
    }

    int mid = ((l + r) >> 1);
    buildTree(u<<1, l, mid);
    buildTree(u << 1 | 1, mid + 1, r);
    pushUp(u);
}

void Update(int a, int b, long long k, int l, int r, int u){
    if(a <= l && b >= r){
        Sum[u] += (r - l + 1) * k;
        Add[u] += k;
        return;
    }

    pushDown(u, r - l + 1);
    int mid = ((l + r) >> 1);
    if(a <= mid){
        Update(a, b, k, l, mid, u << 1);
    }
    if(b > mid){
        Update(a, b, k, mid + 1, r, u << 1 | 1);
    }
    pushUp(u);
}

long long Query(int x, int y, int l, int r, int u){
    if(x <= l && y >= r){
        return Sum[u];
    }
    pushDown(u, r - l + 1);

    long long ans = 0;
    int mid = ((r + l) >> 1);
    if(x <= mid){
        ans += Query(x, y, l, mid, u << 1);
    }
    if(y > mid){
        ans += Query(x, y, mid + 1, r, u << 1 | 1);
    }

    return ans;
}

void solveit(){
    buildTree(1, 1, n);
    int choice;
    while(m --){
        cin >> choice;
        if(choice == 1){
            int x, y;
            long long k;
            cin >> x >> y >> k;
            Update(x, y, k, 1, n, 1);
        }else{
            int x, y;
            cin >> x >> y;
            cout << Query(x, y, 1, n, 1) << endl;
        }
    }

}

int main(){
    cin >> n >> m;
    solveit();
    return 0;
}