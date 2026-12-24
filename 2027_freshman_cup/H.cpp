#include <bits/stdc++.h>
using namespace std;



string maps_[1000][1000];
int val, n;
int ans = -1;

int moves_[2][2]{
    {1, 0},
    {0, 1}
};

void dfs(int i, int j, int sum){
    if(maps_[i][j] == "E"){
        ans = max(ans, sum);
        return;
    }
    for(int ii = 0;ii < 2;++ ii){
        int dx = i + moves_[ii][0];
        int dy = j + moves_[ii][1];

        if(dx >= 0 && dx < n && dy >= 0 && dy < n && maps_[dx][dy] != "X" ){
            int val = 0;
            if(maps_[dx][dy] != "E"){
                val = stoi(maps_[dx][dy]);
                
            }
            dfs(dx, dy, sum + val);
        }
        

    }

}

int main(){
    cin >> n;

    for(int i = 0;i < n;++ i){
        for(int j = 0;j < n;++ j){   
            cin >> maps_[i][j];
        }
    }

    dfs(0, 0, 0);
    cout << ans << endl;



}