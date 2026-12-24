#include <bits/stdc++.h>
using namespace std;

static const int N = 1010;
int pre[N], in[N], post[N];
int t;

struct Node{
    int val;
    Node* l, *r;
    Node(int val = 0, Node* l = NULL, Node* r = NULL):val(val), l(l), r(r){}
};

void buildtree_(int l, int r, Node*& root, int& t){
    int flag = -1;
    for(int i = l;i <= r;++ i){
        if(in[i] == pre[t]) {
            flag = i;
            break;
        }
    }

    if(flag == -1) return;

    root = new Node(in[flag]);
    t++;

    if(flag > l) buildtree_(l, flag-1, root->l, t);
    if(flag < r) buildtree_(flag+1, r, root->r, t);
}

void postorder(Node* root){
    if(root != NULL){
        postorder(root->l);
        postorder(root->r);
        cout << root->val << ' ';
    }
}

void remove_tree(Node* root){
    if(root == NULL) return;
    remove_tree(root->l);
    remove_tree(root->r);
    delete root;
}


int main(){
    int n;
    while(cin >> n){        
        for(int i = 0;i < n;++ i) cin >> pre[i];
        for(int i = 0;i < n;++ i) cin >> in[i];

        Node* root = new Node(pre[0]);

        buildtree_(0, n-1, root, t);
        postorder(root);
    }
    
}