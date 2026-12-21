#include<bits/stdc++.h>
using namespace std;
int t;
string a,b;
int main(){
    cin>>t;
    while(t--){
        cin>>a>>b;
        map<char,int>mpa,mpb;
        for(auto d:a) mpa[d]++;
        for(auto d:b) mpb[d]++;
        bool flag=1;
        for(char c='a';c<='z';c++)
            if(mpa[c]%2!=mpb[c]%2) flag=0;
        cout<<flag;
    }
    return 0;
}