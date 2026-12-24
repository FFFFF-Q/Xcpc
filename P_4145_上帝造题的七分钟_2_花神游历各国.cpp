#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1e5 + 10;

struct Node{
    long long sum_;
    long long maxnum_;
};
Node Tree[MAXN << 2];

long long Sum[MAXN << 2];
long long Datas_[MAXN];
long long Maxnum[MAXN << 2];

int N, M, Cnt;

void pushUp(int u){
    Tree[u].sum_ = Tree[u << 1].sum_ + Tree[u << 1 | 1].sum_;
    Tree[u].maxnum_ = max(Tree[u << 1].maxnum_, Tree[u << 1 | 1].maxnum_);
}

void buildTree(int u,int l, int r){
    if(l == r){
        long long t;
        cin >> t;

        Tree[u].maxnum_ = t;
        Tree[u].sum_ = t;
        return;
    }

    int mid = ((l + r) >> 1);
    buildTree(u << 1, l, mid);
    buildTree(u << 1 | 1, mid + 1, r);
    pushUp(u);
}

void update(int a, int b, int l, int r,int u){
    if(Tree[u].maxnum_ <= 1) return;

    if(l == r){
        Tree[u].sum_ = (long long)sqrt(Tree[u].sum_);
        Tree[u].maxnum_ = Tree[u].sum_;
        return;
    }

    int mid = ((l + r) >> 1);
    if(a <= mid){
        update(a, b, l, mid, u << 1);
    }
    if(b > mid){
        update(a, b, mid + 1, r, u << 1 | 1);
    }
    pushUp(u);
}

long long Query(int a, int b, int l, int r, int u){
    if(a <= l && b >= r){
        return Tree[u].sum_;
    }


    int mid = ((l + r) >> 1);
    long long ans = 0;
    if(a <= mid){
       ans += Query(a, b, l, mid, u << 1);
    }
    if(b > mid){
        ans += Query(a, b, mid + 1, r, u << 1 | 1);
    }

    return ans;
}

void solveit(){
    buildTree(1, 1, N);
    
    cin >> M;
    while(M --){
        int choice, l, r;
        cin >> choice >> l >> r;

        if(l > r) swap(l, r);
        if(choice == 0){
            update(l, r, 1, N, 1);
        }else{
            cout << Query(l, r, 1, N, 1) << endl;
        }
    }

}

int main(){
    cin >> N;
    solveit();

    return 0;
}