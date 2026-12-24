//离线处理
#include <bits/stdc++.h>
#define REP(i, a, b) for(int i = a; i <= b; ++ i)

using namespace std;

struct Edge{
    int u, v;
    bool e;

    void read(){
        cin >> u >> v;
        e = 1;
    }
};
Edge Edges[60010];

struct Query{
    char op;
    int x, k;
};
Query Querys[500010];
int QuerysNumber;

int Fa[20010];
int Weights[20010];
int Pre[20010], Size[20010];
int Tree[20010][2];
int Roots[20010];
int N, M;
int Op, X, K;
int CaseNum = 1;

void Push_up(int x){
    Size[x] = Size[Tree[x][0]] + Size[Tree[x][1]] + 1;
}

int Find(int x){
    return x == Fa[x] ? x : Fa[x] = Find(Fa[x]);
}

void Rorate(int x){
    int y = Pre[x], z = Pre[y];
    int d = (Tree[y][1] == x);      // x 是 y 的右儿子则 d=1

    Tree[y][d] = Tree[x][d ^ 1];
    if(Tree[x][d ^ 1]) Pre[Tree[x][d ^ 1]] = y;

    Tree[x][d ^ 1] = y;
    Pre[y] = x;
    Pre[x] = z;

    if(z) Tree[z][Tree[z][1] == y] = x;

    Push_up(y);
    Push_up(x);
}


void Splay(int x, int goal){
    while(Pre[x] != goal){
        int y = Pre[x], z = Pre[y];
        if(z != goal){
            bool same = (Tree[y][1] == x) == (Tree[z][1] == y);
            if(same) Rorate(y);
            else Rorate(x);
        }
        Rorate(x);
    }
}


void Insert(int& root, int x){
    if(!root){
        root = x;
        Pre[x] = 0;
        return;
    }
    int cur = root, pa = 0;
    while(cur){
        pa = cur;
        if(Weights[cur] < Weights[x]) cur = Tree[cur][1];
        else cur = Tree[cur][0];
    }
    Pre[x] = pa;
    if(Weights[pa] < Weights[x]) Tree[pa][1] = x;
    else Tree[pa][0] = x;
    Splay(x, 0);
    root = x;
}


int Kth(int root, int k){
    if(!root || k <= 0 || k > Size[root]) return 0;
    int x = root;
    while(x){
        int s = Tree[x][1] ? Size[Tree[x][1]] : 0;
        if(k == s + 1) return Weights[x];
        if(k < s + 1) x = Tree[x][1];
        else { k -= s + 1; x = Tree[x][0]; }
    }
    return 0;
}


void RemoveRoot(int& root){
    int x = root;
    if(!Tree[x][0] && !Tree[x][1]){
        root = 0;
    }else if(!Tree[x][0]){
        root = Tree[x][1];
        Pre[root] = 0;
    }else if(!Tree[x][1]){
        root = Tree[x][0];
        Pre[root] = 0;
    }else{
        int lmax = Tree[x][0];
        while(Tree[lmax][1]) lmax = Tree[lmax][1];
        Splay(lmax, x);                 // 旋到 x 的左儿子位置
        Tree[lmax][1] = Tree[x][1];
        if(Tree[x][1]) Pre[Tree[x][1]] = lmax;
        root = lmax;
        Pre[lmax] = 0;
        Push_up(lmax);
    }
    Tree[x][0] = Tree[x][1] = Pre[x] = 0;
    Size[x] = 1;
    //删除后孤立
}

void Insertall(int small, int& big){
    if(!small) return;
    int l = Tree[small][0], r = Tree[small][1];
    Insertall(l, big);
    Insertall(r, big);
    Tree[small][0] = Tree[small][1] = 0;
    Pre[small] = 0;
    Size[small] = 1;
    Insert(big, small);
}

void Mergesplay(int u, int v){
    u = Find(u); v = Find(v);
    if(u == v) return;
    if(Size[Roots[u]] < Size[Roots[v]]) swap(u, v);
    Insertall(Roots[v], Roots[u]);
    Fa[v] = u;
}

void solveit(){
    REP(i, 1, N) cin >> Weights[i];
    REP(i, 1, M) Edges[i].read();

    char operats[20];
    while(cin >> operats && operats[0] != 'E'){
        Op = operats[0];
        if(Op == 'D'){
            cin >> X;
            Edges[X].e = 0;
            Querys[++ QuerysNumber] = {'D', X, 0};
        }else if(Op == 'C'){
            cin >> X >> K;
            Querys[++ QuerysNumber] = {'C', X, Weights[X]};
            Weights[X] = K;
        }else{
            cin >> X >> K;
            Querys[++ QuerysNumber] = {'Q', X, K};
        }
    }


    REP(i, 1, N){
        Fa[i] = i;
        Roots[i] = i;
        Pre[i] = 0;
        Tree[i][0] = Tree[i][1] = 0;
        Size[i] = 1;
    }

   
    REP(i, 1, M){
        if(Edges[i].e){
            Mergesplay(Edges[i].u, Edges[i].v);
        }
    }

    long long ans = 0;
    int cnt = 0;

    // 倒序处理
    for(int i = QuerysNumber; i > 0; -- i){
        Op = Querys[i].op;
        X = Querys[i].x;
        K = Querys[i].k;

        if(Op == 'C'){
            int r = Find(X);
            Splay(X, 0);            
            Roots[r] = X;          
            RemoveRoot(Roots[r]);   
            Weights[X] = K;         
            Insert(Roots[r], X);    
        }else if(Op == 'Q'){
            X = Find(Querys[i].x);
            ans += Kth(Roots[X], Querys[i].k);
            ++ cnt;
        }else{
            int u = Edges[X].u, v = Edges[X].v;
            Mergesplay(u, v);       
        }
    }

    cout << "Case " << CaseNum << ": ";
    printf("%.6f\n", (cnt == 0 ? 0.0 : 1.0 * ans / cnt));
    ++ CaseNum;
}

int main(){
    while(cin >> N >> M && (N || M)){
        QuerysNumber = 0;
        solveit();
    }
    return 0;
}