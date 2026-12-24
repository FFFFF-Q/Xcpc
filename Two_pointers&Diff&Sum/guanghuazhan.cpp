#include <bits/stdc++.h>
using namespace std;
int main(){
    unordered_map<int, int>in_deque;
    deque<int>deq;
    deque<int>ans;
    int n, m;
    vector<int>data;

    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    //data.resize(n);
    //for(int& x : data) cin << x;
    int left = 0, right = 0;
    ans.push_back(0);
    for(int i = 0;i < n;++ i){
        int temp; cin >> temp;
        if(in_deque.size() < m){
            ++ in_deque[temp];
            deq.push_back(temp);
        }
        right = i - 1;
        while(in_deque.size() >= m){
            
            int q = deq[left];
            if(in_deque[q] > 1){
                -- in_deque[q];
                if(!in_deque[q]) in_deque.erase(q);
                ++ left;
            }
            else {
                if(ans.back() - ans.front() > right - left + 1){
                    ans.clear();
                    ans.push_back(left);
                    ans.push_back(right);
                }
                
            }
        }

    }
    
}