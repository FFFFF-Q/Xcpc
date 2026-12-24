#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1010;

struct Node{
    int l, r;
    int color;
};
Node Tree[4*MAXN];

struct Event{
    int x;
    int id;
    int val;
    
    bool operator < (const Event& other) const{
        return x < other.x;
    }
};
Event Events[2*MAXN + 10];

int M, N;
bool Vis[MAXN];

void buildTree(int l, int r, int u){
    Tree[u].l = l;Tree[u].r = r;
    Tree[u].color = 0;
    if(l == r) return ;

    
    int mid = ((l + r) >> 1);
    buildTree(l, mid, u << 1);
    buildTree(mid + 1, r, (u << 1) + 1);
}

void update(int u, int pos, int val){
    if(Tree[u].l == Tree[u].r){
        Tree[u].color = val;
        return;
    }
    int mid = ((Tree[u].l + Tree[u].r) >> 1);
    if(pos <= mid) update(u << 1, pos, val);
    else update((u << 1)+1, pos, val);

    Tree[u].color = max(Tree[u << 1].color, Tree[(u << 1) + 1].color);
}

void solveit(){
    buildTree(1, N, 1);

    int cnt = 0;
    for(int i = 1;i <= N;++ i){
        int t1, t2;
        cin >> t1 >> t2;

        Events[++ cnt] = {t1, i, i};
        Events[++ cnt] = {t2+1, i, 0};
        Vis[i] = false;
    }

    sort(Events + 1, Events + 1 + cnt);

    for(int i = 1;i <= cnt;){
        int x = Events[i].x;

        while(i <= cnt && Events[i].x == x){
            update(1, Events[i].id, Events[i].val);
            ++ i;
        }

       
        if(Tree[1].color) {Vis[Tree[1].color] = true; }
    }

    int ans = 0;
    for(int i = 1;i <= N;++ i){
        if(Vis[i]) ++ ans;
    }

    cout << ans << endl;
}

int main(){
    cin >> M >> N;

    solveit();

    return 0;
}