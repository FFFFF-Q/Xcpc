#include <bits/stdc++.h>
using namespace std;

int main(){
    int data[4] = {1, 3, 4, 2};
    sort(begin(data), end(data));

    do {
        for(int& x : data) cout << x <<' ';
        cout << '\n';

    }while(next_permutation(data, data+4));
}