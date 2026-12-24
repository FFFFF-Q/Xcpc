#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    while(cin >> n){
        if (!n) return 0;
        set<string>comper, total_comper;
        int t = n;
        while(t --){
            string c1, c2;
            cin >> c1 >> c2;
            total_comper.insert(c1);total_comper.insert(c2);
            comper.insert(c2);
               
        }

        if(comper.size() == total_comper.size()-1) cout << "Yes" << endl;
        else cout << "No" << endl;
    }
}