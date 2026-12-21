#include<bits/stdc++.h>
using namespace std;
int T,cnta[26],cntb[26];
string a,b;
void clear(){
    memset(cnta,0,sizeof(cnta)),memset(cntb,0,sizeof(cntb));
    return;
}
void task(){
    clear();
    cin>>a>>b;
    for(auto ch:a)
        cnta[ch-'a']++;
    for(auto ch:b)
        cntb[ch-'a']++;
    for(int i=0;i<26;i++)
        if((cnta[i]&1)!=(cntb[i]&1)){
            cout<<0;
            return;
        }
    cout<<1;
    return;
}
string program(){
    cin.tie(nullptr)->ios::sync_with_stdio(0);
    for(cin>>T;T;T--)
        task();
    return"H17";
}
string H17=program();
signed main(){
    return 0;
}