#include <bits/stdc++.h>

#define ll long long
#define ull unsigned long long
#define i128 __int128
#define endl '\n'
#define pb push_back
#define pf push_front
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fi first
#define se second
#define vei vector<int>
#define pq priority_queue
#define lb lower_bound
#define ub upper_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;


void solve(){
	int n;
	string s;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) cout<<i<<' '<<i+m-1<<endl;
	cin>>s;
	s=" "+s;
	if(s[1]=='0'&&s[m]=='0') return cout<<n<<endl,void();
	if(s[1]=='1'&&s[m]=='1') return cout<<m<<endl,void();
	if(s[1]=='1') for(int i=2;i<=m;i++) if(s[i]=='0') return cout<<i-1<<endl,void();
	if(s[1]=='0') for(int i=2;i<=m;i++) if(s[i]=='1') return cout<<i+m-1<<endl,void();
}
signed main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
	signed T=1;
//	cin>>T;
	while(T--) solve();
	return 0;
}