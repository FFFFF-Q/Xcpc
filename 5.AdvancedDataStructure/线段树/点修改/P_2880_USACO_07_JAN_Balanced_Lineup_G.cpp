#include <bits/stdc++.h>

using namespace std;

static const int MAXN = 5e4 + 10;

int n, q;

struct Node{
    int hest;
    int sest;
};
Node Tree[MAXN << 2];

void pushUp(int u){
    Tree[u].hest = max(Tree[u << 1].hest, Tree[u << 1 | 1].hest);
    Tree[u].sest = min(Tree[u << 1].sest, Tree[u << 1 | 1].sest);
}

void buildTree(int u, int l, int r){
    if(l == r){
        cin >> Tree[u].hest;
        Tree[u].sest = Tree[u].hest;
        return;
    }

    int mid = ((l + r) >> 1);
    buildTree(u << 1, l, mid);
    buildTree(u << 1 | 1, mid + 1, r);
    pushUp(u);
}

int queryhest(int u, int l, int r, int ql, int qr){
    if(ql <= l && qr >= r){
        return Tree[u].hest;
    }
    
    int ansh = -1;
    int mid = ((l + r) >> 1);

    if(ql <= mid){
        ansh = max(ansh, queryhest(u << 1, l, mid, ql, qr));
    }

    if(qr > mid){
        ansh = max(ansh, queryhest(u << 1 | 1, mid + 1, r, ql, qr));
    }

    return ansh;
}

int querysest(int u, int l, int r, int ql, int qr){
    if(ql <= l && qr >= r){
        return Tree[u].sest;
    }
    
    int anss = INT_MAX;
    int mid = ((l + r) >> 1);

    if(ql <= mid){
        anss = min(anss, querysest(u << 1, l, mid, ql, qr));
    }

    if(qr > mid){
        anss = min(anss, querysest(u << 1 | 1, mid + 1, r, ql, qr));
    }

    return anss;
}

void solveIt(){
    buildTree(1, 1, n);

    while(q --){
        int l ,r;
        cin >> l >> r;
        cout << (queryhest(1, 1, n, l, r) - querysest(1, 1, n, l, r)) << endl;
    }
}

int main(){
    cin >> n >> q;
    solveIt();
    return 0;
}
