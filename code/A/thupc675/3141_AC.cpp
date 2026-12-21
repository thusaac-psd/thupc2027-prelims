#include <bits/stdc++.h>

using namespace std;

string a,b;
int t;

int main(){
    cin>>t;
    while(t--){
        cin>>a>>b;
        map<char,int>ta,tb;
        for(int i=0;i<a.size();++i){
            ta[a[i]]++;
        }
        for(int i=0;i<b.size();++i){
            tb[b[i]]++;
        }
        bool st=0;
        for(char i='a';i<='z';++i){
            if((ta[i]%2!=tb[i]%2)){
                cout<<0;
                st=1;
                break;
            }
        }
        if(st==0)
            cout<<1;
    }
    return 0;
}