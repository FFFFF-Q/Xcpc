#include <bits/stdc++.h>
using namespace std;

int nums[1010];

int main(){
    int n, m;
    while(cin >> n >> m){
        for(int i = 1;i <= n;++ i) nums[i] = i;

        int b = 1;
        while(b++ < m){
            next_permutation(nums+1, nums+n+1);
        }

        for(int i = 1;i <= n;++ i) cout << nums[i] << ' ';
        cout << '\n';
    }
}