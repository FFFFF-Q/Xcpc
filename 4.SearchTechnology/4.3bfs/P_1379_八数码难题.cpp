#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 362880;

#define CHECK(x, y) (x < 3 && x >= 0 && y < 3 && y >= 0)
struct Node{
    int states[9];
    int dis;
};

int moves[4][2] = {
    {-1, 0},
    {0, -1},
    {1, 0},
    {0, 1}
};
long factory[] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880}; 
int Visited[MAXN + 10];
int goal[9];

bool Cantor(int str[]){
    long result = 0;
    for(int i = 0;i < 9;++ i){
        int Count_len = 0;
        for(int j = i+1;j < 9;++ j){
            if(str[i] > str[j]){
                ++ Count_len;
            }
        }
        result += Count_len * factory[9-i-1];
    }

    if(Visited[result]) return 1;
    Visited[result] = 1;
    return 0;
}

int bfs(Node Start){
    queue<Node>q;
    q.push(Start);
    
    while(!q.empty()){
        Start = q.front();q.pop();
        if(memcmp(Start.states, goal, sizeof(goal)) == 0){
            return Start.dis;
        }

        int z;
        for(z = 0;z < 9;++ z){
            if(Start.states[z] == 0) break;
        }

        int x = z/3; int y = z%3;
        for(int i = 0;i < 4;++ i){
            int dx = x + moves[i][0];
            int dy = y + moves[i][1];

            if(CHECK(dx, dy)){
                Node new_node;
                memcpy(&new_node, &Start, sizeof(Start));
                swap(new_node.states[x*3 + y], new_node.states[dx*3 + dy]);
                
                if(!Cantor(new_node.states)){    
                    new_node.dis ++;
                    q.push(new_node);
                }
            }

        }
    }
    
    return -1;
}

int main(){
    Node Start;
    Start.dis = 0;
    string s;
    cin >> s;

    for(int i = 0;i < 9;++ i){
        Start.states[i] = s[i] - '0';
    }

    s = "123804765";
    for(int i = 0;i < 9;++ i) goal[i] = s[i] - '0';

    cout << bfs(Start);

}