#include <bits/stdc++.h>
using namespace std;

int N, M, K, tot;
int use_colors[26];
int moves_[2][2]{
    {1, 0},
    {0, 1},
};

struct Node{
    int i;
    int j;
    int k;
};
Node grid[36];

bool check(int i, int j, int k){
    if(j > 0 && grid[i*M + j - 1] == c){
        return false;
    }

    if(i > 0 && grid[(i-1)*M + j] == c){
        return false;
    }
}

bool dfs(int pos){
    if(pos == N*M){
        return true;
    }

    int x = pos / M;
    int y = pos % M - 1;

    for(int t = 0;t < 2;++ t){
        int dx = x + moves_[t][0];
        int dy = y + moves_[t][1];
        int z = dx*M + dy;
        if(grid[z].k != 0) continue;

        for(int m = 0;m < K;++ m){
            int cur_k = use_colors[m];
            if(cur_k == 0) continue;

            if(dx < N && dy < M && check(dx, dy, cur_k)){
                grid[z].k = cur_k;
                use_colors[m] --;
                
                grid[z].k = 0;
                use_colors[m] ++;
            }
            if(dfs(z)){
                return true;
            }

        }
    }
}

int main(){
    int t;
    cin >> t;

    while(t --){
        int cnt = 1;
        tot = 0;
        cin >> N >> M >> K;
        for(int i = 0;i < K;++ i) {
            cin >> use_colors[i];
            //cout << use_colors[i] << '!';
        }
        cout << "Case #" << cnt <<':'<< endl;
        cnt ++;
        for(int i = 0;i < K;++ i){
            grid[0].k = use_colors[i];
            dfs(1,1);
        }
        if(tot == 0) cout << "NO" <<endl;
        else {
            cout << "YES\n";
            int temp = 0;
            for(auto& x: grid){
                temp ++;
                cout << x.k;
                cout << (temp%N)?'\n':' ';
            }
        } 
    }
}