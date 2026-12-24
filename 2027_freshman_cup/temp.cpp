#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 1000 + 10;

struct Node{
    int l, r;
    int post;
};
Node Tree[(1000<<2) + 10];

struct Event{
    int x;
    int id;
    int val;
    bool operator < (const Event& b)const{
        return x < b.x;
    }
};
Event Events[MAXM << 1];

int N, M;
bool Vis[MAXM];

void buildTree(int u, int l, int r){
    Tree[u].l = l;Tree[u].r = r;
    Tree[u].post = 0;
    if(l == r){
        return;
    }

    int mid = (l + r) >> 1;
    buildTree(u << 1, l, mid);
    buildTree(u << 1 | 1, mid + 1, r);
}

void update(int u, int l, int r, int pos, int val){
    if(l == r){
        Tree[u].post = val;
        return;
    }

    int mid = ((l + r) >> 1);
    if(pos <= mid){
        update(u << 1, l, mid, pos, val);
    }else{
        update(u << 1 | 1,mid + 1, r, pos,  val);
    }

    Tree[u].post = max(Tree[u << 1].post, Tree[u << 1 | 1].post);
}

void solveit(){
    buildTree(1, 1, M);
    int cnt = 0;
    for(int i = 1;i <= M;++ i){
        int l, r;
        cin >> l >> r;
        Events[++ cnt] = {l, i, i};
        Events[++ cnt] = {r+1, i, 0};
        
    }
    sort(Events+1, Events+1+cnt);

    for(int i = 1;i <= cnt;){
        int x = Events[i].x;
        while(i <= cnt && Events[i].x == x){
            update(1, 1, M, Events[i].id, Events[i].val);
            ++ i;
        }
        //cout << Tree[1].post  << << endl;
       if(Tree[1].post) Vis[Tree[1].post] = true;
    }

    int ans = 0;
    for(int i = 1;i <= M;++ i){
        if(Vis[i]) ++ ans;
    }
    cout << ans;
}

int main(){
    cin >> N >> M;
    solveit();
    return 0;
}