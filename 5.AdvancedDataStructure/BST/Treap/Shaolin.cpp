#include <bits/stdc++.h>
using namespace std;

map<int, int>mp;

struct Node{
    int size;
    int rank;
    int key;

    Node* son[2];
    bool operator < (const Node &a)const{return rank < a.rank;}
    int cmp(int x)const{
        if(x==key) return -1;
        return x<key?0:1;
    } 
    void update(){
        size = 1;
        if(son[0] != NULL) size += son[0]->size;
        if(son[1] != NULL) size += son[1]->size;
    }
};

void rorate(Node* &o, int d){
    Node* k = o->son[d^1];
    o->son[d^1] = k->son[d];
    k->son[d] = o;
    o->update();
    k->update();
    o = k;
}

void insert(Node* &o, int x){
    if(o == NULL){
        o = new Node();
        o->key = x;
        o->son[0] = o->son[1] = NULL;
        o->rank = rand();
        o->size = 1;
    }else{
        if(x <= o->key){ 
            insert(o->son[0], x);
            o->update();
            if(o < o->son[0]) rorate(o, 1);
        }
        else {
            insert(o->son[1], x);
            o->update();
            if(o < o->son[1]) rorate(o, 0);
        }
    }
}

int kth(Node* o, int k){
    if(o == NULL || k <= 0 || k > o->size) return -1;

    int s = o->son[1] == NULL ? 0: o->son[1]->size;
    if(k == s+1) return o->key;
    else if(k <= s) return kth(o->son[1], k);
    else return kth(o->son[0], k-s-1);
}

Node* find2(Node* o, int k){
    if(o == NULL) return NULL;
    int d = o->cmp(k);
    if(d == -1) return o;
    return find2(o->son[d], k);
}

int find(Node* o, int k){
    if(o == NULL) return -1;
    int d = o->cmp(k);
    if(d == -1) return o->son[1] == NULL ? 1: o->son[1]->size + 1;
    else if(d == 1){
        return find(o->son[d], k);
    }
    else {
        int temp = find(o->son[d], k);
        if(temp == -1) return -1;
        return o->son[1] == NULL ? temp+1: temp+1+o->son[1]->size; 
    }
}

int main(){
    int n;
    
    while(~scanf("%d", &n) && n){
        mp.clear();
        mp[1000000000] = 1;
        srand(time(NULL));
        Node* root = NULL;
        insert(root, 1000000000);

        for(int i = 0;i < n;++ i){
            int k, g;
            cin >> k >> g;
            mp[g] = k;
           
            insert(root, g);

            int t = find(root, g);
            int ans1, ans2, ans3;
            ans1 = kth(root, t-1);
            ans2 = kth(root, t+1);

            if(ans1 != -1 && ans2 != -1){
                if(abs(ans1 - g) < abs(ans2 - g)) cout << k << ' '<< mp[ans1] << endl;
                else cout << k << ' ' << mp[ans2] << endl;
            }else if(ans1 == -1) cout << k << ' '<< mp[ans2] << endl;
            else cout << k << ' '<< mp[ans1] << endl; 
        }


    }

    
}