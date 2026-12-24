#include <bits/stdc++.h>
using namespace std;

int datas[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int num = 0;    

int Prem(int begin, int end){
    if(begin == 3){
        cout << datas[0] << datas[1] << datas[2] << endl;
        num ++;
    }else{
        for(int i = begin;i <= end;++ i){
            swap(datas[begin], datas[i]);
            Prem(begin+1, end);
            swap(datas[begin], datas[i]);
        }
    }
    return num;
}

int main(){
    Prem(0, 9);
    cout << num << endl;
}