#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=2e6+5;

long long n,f[30];
string s,t;

void solve(){
	mem(f);
	cin>>s>>t;
	for(int i=0;i<s.size();i++) f[s[i]-'a']^=1;
	for(int i=0;i<t.size();i++) f[t[i]-'a']^=1;
	int fl=0;
	for(int i=0;i<26;i++) fl|=f[i];
	cout<<(!fl);
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--) solve();
}
