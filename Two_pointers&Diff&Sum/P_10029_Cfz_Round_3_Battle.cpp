#include <bits/stdc++.h>
using namespace std;

int t ;

int main(){
    cin >> t;

    while(t --){
        int n, m , p;
        cin >> n >> m >> p;

        if(n > p && m > p){
            cout << "Lasting Battle" << endl;
        }else{

            if(m == p && n < p){
                cout << "Bob" << endl;
                continue;
            }else if(n < p & m == p){
                cout << "Alice" << endl;
                continue;
            }else{
                int ali = n/(n%p);
                int bob = m/(m%p);
                if(ali <= bob){
                    cout << "Alice" << endl;

                }else{
                    cout << "Bob" << endl;
                }
            }

        }
    }
}