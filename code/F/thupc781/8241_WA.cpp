#include<bits/stdc++.h>
#define pb push_back
using namespace std;
typedef long long ll;
void solve()
{
	ll n;
	cin>>n;
	map<ll,vector<ll>> mp;
	ll sum=0;
	for(ll t,i=1;i<=n;i++) cin>>t,mp[t].push_back(i),sum+=t;
	vector<array<ll,4>> ans;
	for(auto &[val,tmp]:mp)
	{
		if(sum==val) break;
		ll t=tmp.size()&1;
		if(!t) for(ll i=0;i<tmp.size();i+=2) ans.push_back({2,tmp[i],tmp[i+1],0}),mp[val*2].pb(min(tmp[i],tmp[i+1]));
		else
		{
			if(tmp.size()<3)
			{
				cout<<"No\n";
				return ;
			}
			ans.push_back({3,tmp[0],tmp[1],tmp[2]}),mp[val*3].pb(min({tmp[0],tmp[1],tmp[2]}));
			for(ll i=3;i<tmp.size();i+=2) ans.push_back({2,tmp[i],tmp[i+1],0}),mp[val*2].pb(min(tmp[i],tmp[i+1]));
		}
	}
	cout<<"Yes\n";
	for(auto t:ans)
	{
		if(t[0]==2) cout<<t[0]<<" "<<t[1]<<" "<<t[2]<<"\n";
		else cout<<t[0]<<" "<<t[1]<<" "<<t[2]<<" "<<t[3]<<"\n";
	}
}
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll T;
	cin>>T;
	while(T--) solve();
}