#include <bits/stdc++.h>
using namespace std;

int tosearch[11];

struct Node{
    int k;
    Node*l, *r;
    Node(int k = 0,  Node* l = NULL, Node* r = NULL):k(k), l(l), r(r){}
};
Node* tosear_root = NULL;

void BSTbuid(Node*& node, int k){
    if(node == NULL){
        node = new Node(k);
        return;
    }

    if(k <= node->k){
        BSTbuid(node->l, k);
    }else{
        BSTbuid(node->r, k);
    }
}

void bfs_(Node*& head_){
    int ord = 1;
    queue<Node*>q;
    q.push(head_);

    while(!q.empty()){
        Node* it = q.front();q.pop();
        if(it == NULL) continue;
        tosearch[ord++] = it->k;
        q.push(it->l);q.push(it->r);
    }
}

bool bfs_ok(Node*& head_){
    int ord = 1;
    queue<Node*>q;
    q.push(head_);

    while(!q.empty()){
        Node* it = q.front();q.pop();
        if(it == NULL) continue;
        if(it->k != tosearch[ord++]) return false;
        q.push(it->l);q.push(it->r);
    }

    return true;
}

int main(){
    int n;
    string tosear_;
    
    while(cin >> n && n){
        tosear_root = NULL;
        cin >> tosear_;
        for(int i = 0;i < tosear_.size();++ i){
            BSTbuid(tosear_root, tosear_[i] - '0');
        }
        bfs_(tosear_root);
        

        while(n--){
            Node* root = NULL;
            string data_;
            cin >> data_;
            for(int i = 0;i < data_.size();++ i){
                BSTbuid(root, data_[i] - '0');
            }

            cout << (bfs_ok(root)?"YES\n":"NO\n");

        }
    }
}