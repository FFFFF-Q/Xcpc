#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 10010;
static const int MAXT = 131080;

struct Node{
    int l,r;
    int color;
};
Node Tree[4*MAXN];

struct Event{
    int x;
    int id;
    int val;
    bool operator <(const Event& b) const{
        return x < b.x;
    }
};  
Event Events[2*MAXN];

int L[MAXN];
int R[MAXN];
bool Vis[MAXN];
int c, n;

void buildTree(int l, int r, int u){
    Tree[u].l = l;Tree[u].r = r;
    Tree[u].color = 0;

    if(l == r) {
        return;
    }
    buildTree(l, (l + r) >>1, u << 1);
    buildTree(((l+r)>>1) + 1, r, (u << 1) + 1);
}

void update(int u, int pos, int val){
    if(Tree[u].l == Tree[u].r) {
        Tree[u].color = val;
        return;
    }

    int mid = (Tree[u].l + Tree[u].r) >> 1;
    if(pos <= mid) update(u << 1, pos, val);
    else update((u << 1) + 1, pos, val);

    Tree[u].color = max(Tree[u<<1].color, Tree[(u << 1) + 1].color);

}

void solveit(){

    int cnt = 0;
    for(int i = 1;i <= n;++ i) {
        cin >> L[i] >> R[i];
        Events[++ cnt] = {L[i], i, i};
        Events[++ cnt] = {R[i] + 1, i, 0};
        Vis[i] = false;
    }

    buildTree(1, n, 1);
    sort(Events+1, Events+cnt+1);

    for(int i = 1;i <= cnt;){
        int x = Events[i].x;

        while(i <= cnt && Events[i].x == x){
            update(1,Events[i].id, Events[i].val);
            ++ i;
        }

        if(Tree[1].color > 0){
            Vis[Tree[1].color] = true;
        }
        

    }
    int ans = 0;
    for(int i = 1;i <= n; ++ i){
        if(Vis[i]) ++ ans;
    }

    cout << ans << endl;

}

int main(){
    cin >> c >> n;

    while(c --){
        solveit();
    }
   
    return 0;
}