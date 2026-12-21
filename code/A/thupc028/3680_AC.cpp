#include <bits/stdc++.h>
#define mem(a,v) memset(a,v,sizeof(a))
#define endl '\n'
#define FILE(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout);
#define pii pair<int,int>
#define pll pair<long long,long long>
#define st first
#define nd second
#define pb push_back
using namespace std;
using ll=long long;
using lld=long double;
const int N=1e6+10;
int T,n,m,cnta[26],cntb[26];
string a,b;
void solve(){
    mem(cnta,0),mem(cntb,0);
    cin>>a>>b,n=a.size(),m=b.size();
    for(char ch:a)if(isalpha(ch))cnta[ch-'a']++;
    for(char ch:b)if(isalpha(ch))cntb[ch-'a']++;
    for(int i=0;i<26;i++)if((cnta[i]&1)^(cntb[i]&1))
        return cout<<'0',void();
    cout<<'1';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    // FILE("");
    for(cin>>T;T--;solve());
    return 0;
}
/*
ab
aaba

*/