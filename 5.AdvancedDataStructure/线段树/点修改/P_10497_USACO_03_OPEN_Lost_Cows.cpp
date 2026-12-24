//线段树洛谷
//完全二叉树自下而上建树
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 8010;

int Tree[MAXN], Datas[MAXN], Ans[MAXN];
int last_left;

void buildTree(int n, int last_left){
    int i;
    for(int i = last_left;i < last_left+n;++ i){
        Tree[i] = 1;
    }

    while(last_left != 1){
        for(int i = last_left/2;i < last_left;++ i){
            Tree[i] = Tree[2*i] + Tree[2*i+1];
        }
        last_left /= 2;
    }
}

int Query(int u, int num, int last_left){
    Tree[u] --;
    if(Tree[u] == 0 && u >= last_left) return u;

    if(Tree[u << 1] < num) return Query((u<<1) + 1, num - Tree[u<<1], last_left);
    else return Query(u<<1, num, last_left);
}


int main(){
    int n;
    cin >> n;
    Datas[1] = 0;
    last_left = 1 << (int(log(n)/log(2)) + 1);
    for(int i = 2;i <= n;++ i) cin >> Datas[i];

    buildTree(n, last_left);

    for(int i = n;i > 0;-- i){
        Ans[i] = Query(1, Datas[i]+1, last_left) - last_left + 1;
    }

    for(int i = 1;i <= n; ++ i) cout << Ans[i] << endl;
    return 0;
}
//结构体建树
// #include <bits/stdc++.h>
// using namespace std;

// static const int MAXN = 8010;

// struct Node{
//     int l, r;
//     int len;
// };
// Node Tree[4*MAXN];

// int Datas[MAXN], Ans[MAXN];

// void buildTree(int left, int right, int u){
//     Tree[u].l = left;
//     Tree[u].r = right;
//     Tree[u].len = right - left + 1;
    
//     if(left == right) return ;
//     buildTree(left,(left + right) >> 1, u << 1);
//     buildTree(((left + right) >> 1) + 1, right, (u << 1) + 1);
// }

// int Queryit(int u, int num){
//     //if(Tree[u].len == 0) return 0;
//     Tree[u].len --;
//     if(Tree[u].l == Tree[u].r) return Tree[u].l;

//     if(Tree[u<<1].len < num) Queryit((u << 1)+1, num - Tree[u<<1].len);
//     else return Queryit(u<<1, num);
// }

// int main(){
//     int n;
//     cin >> n;
//     Datas[1] = 0;

//     for(int i = 2;i <= n;++ i) cin >> Datas[i];

//     buildTree(1, n, 1);
    
//     for(int i = n; i > 0; -- i){
//         Ans[i] = Queryit(1, Datas[i]+1);
//     }

//     for(int i = 1;i <= n;++ i) cout << Ans[i] << endl;

//     return 0;
// }

//暴力 枚举
//#include <bits/stdc++.h>
// using namespace std;

// static const int MAXN = 8010;
// int Datas[MAXN];

// int main(){
//     int n;
//     cin >> n;
//     vector<int>ans;
//     for(int i = 1;i < n;++ i)
//     cin >> Datas[i];

//     vector<int>Choices;

//     for(int i = 1;i <= n;++ i)
//     Choices.push_back(i);

//     for(int i = n-1;i > 0;-- i){
//        // cout << Datas[i] << endl;
//         int todele = Choices[Datas[i]];
//         //cout << todele  << '/'<< endl;
//         ans.push_back(todele);
//         erase(Choices, todele);
//     }

//     ans.push_back(Choices[0]);

//     for(int i = (int)ans.size()-1;i >= 0; -- i){
//         cout << ans[i] << endl;
//     }

//     return 0;
// }