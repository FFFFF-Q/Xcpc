#include <bits/stdc++.h>
using namespace std;

#define CHECK(x, y, z) (x < n && y < n && z < n && x >= 0 && y >= 0 && z >=0)

struct Node{
    int x, y, z;
};

Node startt, target;
int moves[6][3] = {
    {-1, 0, 0},
    {0, -1, 0},
    {1, 0, 0},
    {0, 1, 0},
    {0, 0, 1},
    {0, 0, -1}
};


int main(){
    string s;
    while(cin >> s){
        if(s[0] == 'E') continue;
        int n;
        cin >> n;
        vector<vector<vector<char>>>datas(n, vector<vector<char>>(n, vector<char>(n)));
        
        for(int z = 0;z < n;++ z){
            for(int y = 0;y < n;++ y){ 
                for(int x = 0;x < n;++ x){
                    cin >> datas[z][x][y];

                }
            }
        }

        
        cin >> startt.x >> startt.y >> startt.z;
        cin >> target.x >> target.y >> target.z;

        auto bfs = [&](Node startt){
            int cur_ans = 0;
            queue<Node>q;
            q.push(startt);
            datas[startt.z][startt.x][startt.y] = 'P';

            while(!q.empty()){
                int sz = q.size();
                ++ cur_ans;
                while(sz --){    
                    Node Start = q.front();q.pop();
                    for(int i = 0;i < 6;++ i){
                        int dx = moves[i][0], dy = moves[i][1], dz = moves[i][2];
                        Node Next;int& x = Next.x; int& y = Next.y; int& z = Next.z;
                        x = Start.x + dx; y = Start.y + dy; z = Start.z + dz;

                        if(CHECK(x, y, z) && datas[z][x][y] == 'O'){
                            
                            q.push(Next);
                            datas[z][x][y] = 'P';
                            if(z == target.z && y == target.y && x == target.x){
                                return cur_ans;
                            }
                        }
                        
                    }
                }
            }

            return -1;

        };
        int ans = 0;
        if(n > 1)  ans = bfs(startt);
        

        if(ans != -1) cout << n << ' ' << ans << endl;
        else cout << "NO ROUTE" << endl;
    }
}


