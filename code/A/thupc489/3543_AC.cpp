#include<bits/stdc++.h>
using namespace std;
inline void sol(){
    string a,b;cin>>a>>b;
    vector<int>cnta(26,0),cntb(26,0);
    for(char c:a)cnta[c-'a']++;
    for(char c:b)cntb[c-'a']++;
    for(int i=0;i<26;i++)if((cnta[i]&1)^(cntb[i]&1)){cout<<'0';return;}
    cout<<'1';
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int T;cin>>T;
    while(T--)sol();
}
//g++ -std=c++14 -O2 -Wall T1.cpp -o T1