#include <bits/stdc++.h>
using namespace std;


static const int MAXN = 362880 + 10;

#define CHECK(x, y) (x >= 0 && x < 3 && y >= 0 && y < 3)

struct Node{
    int states[9];
    int idx;
    int dis;
};

int moves[4][2] = {
    {1, 0},
    {0, -1},
    {0, 1},
    {-1, 0}
};
char moveschar[4] = {'d', 'l', 'r', 'u'};
char revchar[4] = {'u', 'r', 'l', 'd'};
long factory[] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};
int vis1[MAXN];
int vis2[MAXN];
int dis1[MAXN];
int dis2[MAXN];
int visited[MAXN];
int parents1[MAXN], parents2[MAXN];
char op1[MAXN], op2[MAXN];
int goal[9];
string ans;

int CantorV(int st[]){
    int result = 0;
    for(int i = 0;i < 9;++ i){
        int cnt = 0;
        for(int j = i+1;j < 9;++ j){
            if(st[i] > st[j]) ++ cnt;
        }
        result += cnt * factory[9-i-1];
    }
    return result;
}

string getPath1(int cur_idx){
    string s;
    while(parents1[cur_idx] != -1){
        s += op1[cur_idx];
        cur_idx = parents1[cur_idx];
    }
    reverse(s.begin(), s.end());
    return s;

}

string getPath2(int cur_idx){
    string s;
    while(parents2[cur_idx] != -1){
        s += op2[cur_idx];
        cur_idx = parents2[cur_idx];
    }
    return s;
}

int bidirectionalBFS(Node Start, Node Goal){
    ans = "";
    int sidx = CantorV(Start.states);
    int gidx = CantorV(Goal.states);

    if(sidx == gidx) return 0;

    memset(vis1, 0, sizeof(vis1));
    memset(vis2, 0, sizeof(vis2));
    memset(parents1, -1, sizeof(parents1));
    memset(parents2, -1, sizeof(parents2));

    queue<Node>q, qq;
    
    vis1[sidx] = 1;
    dis1[sidx] = 0;
    Start.idx = sidx;
    Start.dis = 0;
    q.push(Start);

    vis2[gidx] = 1;
    dis2[gidx] = 0;
    Goal.idx = gidx;
    Goal.dis = 0;
    qq.push(Goal);

    while(!q.empty() && !qq.empty()){
        vector <int>meet;

        if(q.size() <= qq.size()){
            int sz = q.size();
            while(sz --){
                Node beg = q.front();q.pop();

                int z;
                for(z = 0;z < 9;++ z) if(beg.states[z] == 0) break;

                int x = z/3, y = z%3;
                for(int i = 0;i < 4; ++ i){
                    Node nex_node = beg;
                    int dx = x + moves[i][0];
                    int dy = y + moves[i][1];

                    if(CHECK(dx, dy)){
                        swap(nex_node.states[x*3 + y], nex_node.states[dx*3 + dy]);
                        int nex_idx = CantorV(nex_node.states);
                        if(vis1[nex_idx] != 1){
                            nex_node.idx = nex_idx;
                            nex_node.dis += 1;
                            dis1[nex_idx] = nex_node.dis;
                            vis1[nex_idx] = 1;
                            parents1[nex_idx] = beg.idx;
                            op1[nex_idx] = moveschar[i];
                            q.push(nex_node);

                            if(vis2[nex_idx]){
                                meet.push_back(nex_idx);
                            }
                        }
                    }
                }
            }
        }else{
            int sz = qq.size();
            while(sz --){
                Node beg = qq.front();qq.pop();

                int z;
                for(z = 0;z < 9;++ z) if(beg.states[z] == 0) break;

                int x = z/3, y = z%3;
                for(int i = 0;i < 4; ++ i){
                    Node nex_node = beg;
                    int dx = x + moves[i][0];
                    int dy = y + moves[i][1];

                    if(CHECK(dx, dy)){
                        swap(nex_node.states[x*3 + y], nex_node.states[dx*3 + dy]);
                        int nex_idx = CantorV(nex_node.states);
                        if(vis2[nex_idx] != 1){
                            vis2[nex_idx] = 1;

                            nex_node.dis += 1;
                            nex_node.idx = nex_idx;

                            dis2[nex_idx] = nex_node.dis;
                            parents2[nex_idx] = beg.idx;
                            op2[nex_idx] = revchar[i];

                            qq.push(nex_node);

                            if(vis1[nex_idx]){
                                meet.push_back(nex_idx);
                            }
                        }else if(dis2[nex_idx] == beg.dis + 1){
                            string candidate(1, revchar[i]);
                            candidate += getPath2(beg.idx);

                            if(candidate < getPath2(nex_idx)){
                                parents2[nex_idx] = beg.idx;
                                op2[nex_idx] = revchar[i];
                            }

                            if(vis1[nex_idx]){
                                meet.push_back(nex_idx);
                            }
                        }
                    }
                }
            }
        }

        if(!meet.empty()){
            int bestDis = INT_MAX;

            for(int& x : meet){
                int len = dis2[x] + dis1[x];
                if(len > bestDis) continue;

                string s = getPath1(x) + getPath2(x);
                if(s < ans || len < bestDis){
                    ans = s;
                    bestDis = len;
                }
            }

            return bestDis;
        }
        
    }
    return 0;
}



int main(){
    int t;
    cin >> t;
    int cnt = 1;
    
    while(t --){
        Node Start, Goal;
        string s;
        cin >> s;
        for(int i = 0;i < 9;++ i){
            if(s[i] != 'X') Start.states[i] = s[i] - '0';
            else Start.states[i] = 0;
        }

        cin >> s;
        for(int i = 0;i < 9;++ i){
            if(s[i] != 'X') Goal.states[i] = s[i] - '0';
            else Goal.states[i] = 0;
        }
        int dep = bidirectionalBFS(Start, Goal);

        std::cout << "Case " << cnt << ": " << dep << '\n';
        std :: cout << ans << '\n';
        ++ cnt;
    }
}