#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;
int zu[39];
inline void solve(){
	string s,t;cin>>s>>t;s=' '+s;t=' '+t;
	int n=s.size()-1,m=t.size()-1;memset(zu,0,sizeof zu);
	for(int i=1;i<=n;i++) zu[s[i]-'a']++;
	for(int i=1;i<=m;i++) zu[t[i]-'a']++;
	for(int i=0;i<=26;i++) if(zu[i]%2!=0){
		cout<<0;return;
	} 
	cout<<1;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int _=1;
	cin>>_;
	while(_--) solve();
//	cerr<<fixed<<setprecision(6)<<((double)clock()/((double)CLOCKS_PER_SEC))<<'\n';
	return 0;
}
