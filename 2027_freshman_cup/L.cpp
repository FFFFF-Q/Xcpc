#include <bits/stdc++.h>
using namespace std;

char c;
int n;

char solution(char c){
        if(c == 'A'){
            if(n%12 == 0){
                return solution('B');
            }
            return 'A';
        }
        if(c == 'B'){
            int t = n;
            int sum = 0;
            long long acc = 1;
            if(t == 0) return solution('C');

            while(t/10){
                int temp = t % 10;
                sum += temp;
                acc *= temp;
                t /= 10;
            }
            if(t != 0){sum += t;acc *= t;}
           // cout << sum << ' ' << acc << endl;
            if(!acc || !(acc%sum)) return solution('C');
            return 'B';
        }
        if(c == 'C'){
            string s = to_string(n);
            char max_odd = '0'-1, min_bin = '9'+1;
            if(s.size() == 1) return solution('D');

            for(int i = 0;i < (int)s.size();++ i){
                if(i%2) max_odd = max(max_odd, s[i]);
                else min_bin = min(min_bin, s[i]);
            }

            //cout << max_odd << ' ' << min_bin << endl;
            if(max_odd > min_bin) return solution('D');
            return 'C';
        }
        if(c == 'D'){
            if(n >= 1 && n % 10 == 0) return solution('A');
            return 'D';
        }
    
}

int main(){
    int t;
    cin >> t;
    
    while(t --){
        cin >> c >> n;
        int nn = n;
        for(int i = 1;i <= nn;++ i){
            n = i;
            c = solution(c) ;
        }
        cout << c << endl;

    }
}