#include <bits/stdc++.h>
using namespace std;

int N, M, ans;
int s[1010];
int height_[1010];

void set_s(){
    for(int i = 1;i <= N;++ i){
        s[i] = i;
    }
}

int find_s(int i){
    int pa = i;
    while(pa != s[pa]) pa = s[pa];
    int now = i, temp;
    
    while(now != pa){
        temp = s[now];
        s[now] = pa;
        now = temp;
    }
    
    return pa;
}

void union_s(){
    for(int i = 0;i < M;++ i){
        int m, n;
        cin >> m >> n;

        int a = find_s(m);
        int b = find_s(n);

        if(height_[a] == height_[b]){
            height_[a] ++;
            s[b] = a;
        }else if(height_[a] < height_[b]){
            s[a] = b;
        }else{
            s[b] = a;
        }
    }
}

void solution_(){
    ans = 0;
    set_s();union_s();
    for(int i = 1;i <= N;++ i){
        if(i == s[i]) ++ ans;
    }
}

int main(){
    int t;
    cin >> t;
    while(t --){
        cin >> N >> M;

        
        solution_();
        cout << ans << endl;
    }
}