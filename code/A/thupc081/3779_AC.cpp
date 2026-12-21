#include<bits/stdc++.h>
#define ll long long
#define int long long
#define pb push_back
#define fi first
#define se second
#define pii pair<int,int>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define tiiii tuple<int,int,int,int>
using namespace std;
string s,t;int T;
int cnt[30];
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>T;
    while(T--){
        cin>>s>>t;
        for(int i=0;i<26;i++){
            cnt[i]=0;
        }
        for(auto c:s){
            cnt[c-'a']++;
        }
        for(auto c:t){
            cnt[c-'a']++;
        }
        bool flag=1;
        for(int i=0;i<26;i++){
            if(cnt[i]&1)flag=0;
        }
        cout<<flag;
    }
}