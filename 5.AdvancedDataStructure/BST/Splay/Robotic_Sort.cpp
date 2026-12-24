#include <bits/stdc++.h>
#define REP(i, a, b) for(int i = a;i <= b;++ i)

using namespace std;

const int MAXN = 100010;

int root;
int rev[MAXN], pre[MAXN], size_[MAXN];
int tree[MAXN][2];

struct Node{
    int val, id;
    bool operator < (const Node& a)const {
        if(val == a.val) return id < a.id;
        return val < a.val;
    }
};
Node Nodes[MAXN];

void pushup(int x){
    size_[x] = size_[tree[x][0]] + size_[tree[x][1]] + 1;
}

void update_rev(int x){
    if(!x) return;
    swap(tree[x][0], tree[x][1]);
    rev[x] ^= 1;
}

void pushdown(int x){
    if(rev[x]){
        update_rev(tree[x][0]);
        update_rev(tree[x][1]);
        rev[x] = 0;
    }
}

void rorate(int x, int c){
    int y = pre[x];
    pushdown(y);
    pushdown(x);
    tree[y][!c] = tree[x][c];
    pre[tree[x][c]] = y;
    if(pre[y]) tree[pre[y]][tree[pre[y]][1] == y] = x;
    pre[x] = pre[y];
    tree[x][c] = y;
    pre[y] = x;
    pushup(y);   
}   

void splay(int x, int goal){
    pushdown(x);
    while(pre[x] != goal){
        if(pre[pre[x]] == goal){
            pushdown(pre[x]);pushdown(x);
            rorate(x, tree[pre[x]][0] == x);
        }else{
            pushdown(pre[pre[x]]);pushdown(pre[x]);pushdown(x);
            int y = pre[x];
            int c = (tree[pre[y]][0] == y);
            if(tree[y][c] == x){
                rorate(x, !c);
                rorate(x, c);
            }else{
                rorate(y, c);
                rorate(x, c);
            }
        }
    }

    pushup(x);
    if(goal == 0) root = x;
}

int get_max(int x){
    pushdown(x);
    while(tree[x][1]){
        x = tree[x][1];
        pushdown(x); 
    }
    return x;

}

void del_root(){
    if(tree[root][0] == 0){
        root = tree[root][1];
        pre[root] = 0;
    }else{
        int m = get_max(tree[root][0]);
        splay(m, root);
        tree[m][1] = tree[root][1];
        pre[tree[root][1]] = m;
        root = m;
        pre[root] = 0;
        pushup(root);
    }
    
}

void newnode(int& x, int fa, int val){
    x = val;
    pre[x] = fa;
    size_[x] = 1;
    rev[x] = 0;
    tree[x][0] = tree[x][1] = 0;
}

void buildtree(int& x, int l, int r, int fa){
    if(l > r) return;
    int mid = (l + r) >> 1;
    newnode(x, fa, mid);
    buildtree(tree[x][0], l, mid-1, x);
    buildtree(tree[x][1], mid + 1, r, x);
    pushup(x);
}

void init(int n){
    root = 0;
    tree[root][0] = tree[root][1] = pre[root] = size_[root] = 0;
    buildtree(root, 1, n, 0);
}

int main(){
    int n;
    while(scanf(" %d", &n) && n){
        init(n);
        REP(i, 1, n){
            cin >> Nodes[i].val;
            Nodes[i].id = i;
        }

        sort(Nodes+1, Nodes+1+n);
        for(int i = 1;i < n;++ i){
            splay(Nodes[i].id, 0);
            update_rev(tree[root][0]);
            cout << i + size_[tree[root][0]] << ' ';
            del_root();
        }
        
        cout << n << endl;
    }

    return 0;

} 