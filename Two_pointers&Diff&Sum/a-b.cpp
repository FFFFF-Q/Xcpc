#include <bits/stdc++.h>
using namespace std;



int main(){
    vector<int>a;
    vector<int>b;
    int ans = 0;

    ios_base :: sync_with_stdio(false);
    cin.tie(NULL);

    int n,c;
    cin >> n >> c;
  
    a.resize(n);
    b.resize(n);
    for(int& x : a) cin >> x;
    sort(a.begin(), a.end());

    for(int i = 0 ;i < n; ++ i) b[i] = a[i] + c; 
    sort(b.begin(), b.end());
    
    for(int i = 0 ;i < n; ++ i){
        int left = 0,  right = n;
        while(left <= right-1){
            int mid = (left + right - 1) / 2;
            if(b[i] == a[mid]){
                ans ++;
                break;
            }
            else if(b[i] < a[mid]){
                right = mid - 1; 
            }else{
                left = mid + 1;
            }
    }
}
cout << ans;
}
