#include<bits/stdc++.h>
#define int long long
#define mp make_pair
#define fi first
#define se second
#define lb lower_bound
#define fr front()
#define pii pair<int,int>
using namespace std;

int t;
string a,b,pa,pb;
stack<char> aa,bb;
int na[26],nb[26];

signed main(){
    ios::sync_with_stdio(false);
    cin>>t;
    while(t--){
        cin>>a>>b;
        int n=a.length(),m=b.length();
        for(int i=0;i<26;i++)na[i]=0,nb[i]=0;
        for(auto i:a)na[i-'a']++;
        for(auto i:b)nb[i-'a']++;
        for(int i=0;i<26;i++){
            if(na[i]%2!=nb[i]%2){
                cout<<0;goto nxt;
            }
        }
        cout<<1;
        nxt:continue;
    }
}
/*
bc
cbcc
cbcbcb
cbbb
cbbb
cb


*/