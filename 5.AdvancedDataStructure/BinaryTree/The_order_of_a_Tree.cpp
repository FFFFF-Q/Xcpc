#include <bits/stdc++.h>
using namespace std;

struct Node{
    int k;
    Node*l, *r;
    Node(int k = 0, Node* l = NULL, Node* r = NULL):k(k),l(l), r(r){}
};
Node* root;

void buildtree_(Node*& node, int k){
    if(node == NULL){
        node = new Node(k);
        return;
    }

    if(k <= node->k){
        buildtree_(node->l, k);
    }else{
        buildtree_(node->r, k);
    }
}



void preordertree(Node* node){
    if(node == NULL) return;
    cout << node->k << ' ';
    preordertree(node->l);
    preordertree(node->r);
    
}

int main(){
    int n;
    while(cin >> n){
        root = NULL;
        for(int i = 0;i < n;++ i){
            int t;
            cin >> t;
            buildtree_(root, t);
        }
        preordertree(root);
        cout << endl;
    }
}