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

int cnt[128];
void solve(){
	string a,b;
	cin>>a>>b;
	for(int i='a';i<='z';i++) cnt[i]=0;
	for(int i=0;i<a.size();i++) cnt[a[i]]++;
	for(int i=0;i<b.size();i++) cnt[b[i]]++;
	for(int i='a';i<='z';i++) if(cnt[i]%2!=0) return cout<<0,void();
	cout<<1;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	signed T=1;
	cin>>T;
	while(T--) solve();
	return 0;
}