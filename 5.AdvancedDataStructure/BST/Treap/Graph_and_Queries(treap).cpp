#include <bits/stdc++.h>
#define REP(i, a, b) for(int i = a; i <= b; ++ i)

using namespace std;

static const int MAXN = 20010;
static const int MAXM = 60010;

struct Node{
    int weight;
    int rank;
    int size;
    Node* son[2];

    bool operator < (const Node& a)const{return rank < a.rank;}

    int cmp(int b){
        if(weight == b) return -1;
        return weight < b ? 1: 0;
    }

    void update_(){
        size = 1;
        if(son[0] != NULL) size += son[0]->size;
        if(son[1] != NULL) size += son[1]->size;
    }
};
Node* Roots[MAXN];

struct Edge{
    int u, v;
    int e;

    void read(){
        cin >> u >> v;
        e = 1;
    }
};
Edge Edges[MAXM];

struct Query{
    char op;
    int x, k;
};
Query Querys[500010];
int Query_num;

int Fa[MAXN], weights[MAXN];
char Ops[20];
int X, K;
int N, M;

void Rorate(Node*& o, int d){
    Node* t = o->son[d^1];
    o->son[d^1] = t->son[d];
    t->son[d] = o;
    o->update_();
    t->update_();
    o = t;
}

void Insert_(Node*& o, int x){
    if(o == NULL){
        o = new Node();
        o->weight = x;
        o->size = 1;
        o->son[0] = o->son[1] = NULL;
        o->rank = rand();
    }else{
        if(x <= o->weight){
            Insert_(o->son[0], x);
            o->update_();
            if(*o < *o->son[0]) Rorate(o, 1);
        }else{
            Insert_(o->son[1], x);
            o->update_();
            if(*o < *o->son[1]) Rorate(o, 0);
        }
    }
}

int Kth(Node*& o, int k){
    if(o == NULL || o->size < k || k <= 0) return 0;
    int s = (o->son[1] == NULL ? 0 :o->son[1]->size);
    if(k == s+1) return o->weight;
    else if(k < s+1) return Kth(o->son[1], k);
    else return  Kth(o->son[0], k-s-1);
}

int Find(int x){
    return (x == Fa[x] ? x : Fa[x] = Find(Fa[x]));
}

void Remove(Node*& o, int k){
    if(o == NULL) return;
    if(o->weight == k){
        if(o->son[0] == NULL && o->son[1] == NULL){
            delete o;
            o = NULL;
        }else if(o->son[0] && o->son[1]){
            int d = (*o->son[0] < *o->son[1] ? 0: 1);
            Rorate(o, d);
            Remove(o->son[d], k);
            o->update_(); 
        }else{
            Node* temp = o;
            int t = o->son[0] ? 0: 1;
            o = o->son[t];
            delete temp;
            temp = NULL; 
        }
        return;
    }
    int t = o->cmp(k);
    Remove(o->son[t], k);
    if(o) o->update_();

}

void Insertall(Node*& small, Node*& big){
    if(!small) return;
    Insertall(small->son[0], big);
    Insertall(small->son[1], big);
    Insert_(big, small->weight);
    delete small;
    small = NULL;
}

void Mergethreap(int u, int v){
    u = Find(u), v = Find(v);
    if(u == v) return;
    if(Roots[u]->size < Roots[v]->size) swap(u, v);
    Insertall(Roots[v], Roots[u]);
    Fa[v] = u;
}

void Free(Node*& o){
    if(o == NULL) return;
    Free(o->son[0]);
    Free(o->son[1]);
    delete o;
    o = NULL;
}

int main(){
    int c = 1;
    while(scanf("%d %d", &N, &M) && (N || M)){
        srand(time(NULL));
        
        REP(i, 1, N) Fa[i] = i;
        REP(i, 1, N) cin >> weights[i];
        REP(i, 1, M) Edges[i].read();

        Query_num = 0;

        while(scanf("%s", Ops) && Ops[0] != 'E'){
            int op = Ops[0];
            if(op == 'D'){
                cin >> X;
                Edges[X].e = 0;
                Querys[++ Query_num] = {'D', X, 0};
            }else if(op == 'C'){
                cin >> X >> K;
                Querys[++ Query_num] = {'C', X, weights[X]};
                weights[X] = K;
            }else{
                cin >> X >> K;
                Querys[++ Query_num] = {'Q', X, K};
            }
        }

        REP(i, 1, N) Insert_(Roots[i], weights[i]);
        REP(i, 1, M){
            if(Edges[i].e){
                Mergethreap(Edges[i].u, Edges[i].v);
            }
        }

        long long ans = 0;
        int cnt = 0;
        for(int i = Query_num;i > 0; -- i){
            int q = Querys[i].op;
            if(q == 'Q'){
                X = Find(Querys[i].x);
                ans += Kth(Roots[X], Querys[i].k);
                ++ cnt;
            }else if(q == 'C'){
                X = Find(Querys[i].x);
                K = Querys[i].k;
                Remove(Roots[X], weights[Querys[i].x]);
                Insert_(Roots[X], K);
                weights[Querys[i].x] = K;
            }else {
                X = Querys[i].x;
                int u = Edges[X].u, v =Edges[X].v;
                Mergethreap(u, v);
            }
        }
        cout << "Case " << c <<": ";
        printf("%.6f\n", (cnt == 0 ? 0.0: 1.0*ans/cnt));
        ++ c; 

        REP(i, 1, N) Free(Roots[i]);
    }

}