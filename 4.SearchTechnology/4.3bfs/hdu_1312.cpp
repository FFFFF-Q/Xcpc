#include <bits/stdc++.h>
using namespace std;

char room[23][23];
int Move[4][2]{
    {-1, 0},
    {0, 1},
    {1, 0},
    {0, -1}
};
int num;
int W, H;

#define CHECK(x, y) (x < H && x >= 0 && y < W && y >= 0)
struct Node{int x, y;};

void bfs(int dx, int dy){
    num = 1;
    queue<Node>q;
    Node start, next;
    start.x = dx; start.y = dy;
    q.push(start);

    while(!q.empty()){
        start = q.front(); q.pop();

        for(int i = 0;i < 4;++ i){
            int& nx = next.x; int& ny = next.y;
            nx = start.x + Move[i][1];
            ny = start.y + Move[i][0];

            if(CHECK(nx, ny) && room[nx][ny] == '.'){
                room[nx][ny] = '#';
                q.push(next);
                num ++;
            }
        }
    }

}

int main(){
    while(true){
        cin >> W >> H;
        int dx, dy;

        if(!W && !H) return 0;

        for(int i = 0;i < H;++ i){
            for(int j = 0;j < W;++ j){
                cin >> room[i][j];
                if(room[i][j] == '@'){
                    dx = i; dy = j;
                }
            }
        }

        bfs(dx, dy);
        cout << num << endl;
    }
    
    

}
