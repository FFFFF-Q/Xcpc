#include <bits/stdc++.h>


using namespace std;

struct Pati{
    int k;
    int rank;
    bool operator<(const Pati& O) const{
        if(rank != O.rank)
            return rank < O.rank;
        return k > O.k;
    }
};

int main(){
    int t;

        while(cin >> t){
            vector<priority_queue<Pati>>docs(4);
            int k = 1;
            while(t--){
               
                string s;
                cin >> s;

                if(s[0] == 'I'){
                    int rk, doc;
                    cin >> doc >> rk;
                    docs[doc].push({k ++, rk});
                }else{
                    int doc;cin >> doc;
                    if(docs[doc].empty()){
                        cout << "EMPTY" << endl;
                        continue;
                    }
                    Pati temp = docs[doc].top();
                    docs[doc].pop();
                    cout << temp.k << endl;
                }
            }
    }
}