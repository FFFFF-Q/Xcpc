#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;
    
    getchar();

    while(t --){
        stack<char>s;
        
        while(true){
            char ch = getchar();
            if(ch == ' ' || ch == '\n' || ch == EOF){
                while(!s.empty()){
                    cout << s.top();s.pop();
                }
                cout << ' ';
                if(ch == EOF || ch == '\n'){
                    cout << endl;
                    break;
                }
                
            }else{
                s.push(ch);
            }
           
        }
         
    }
}