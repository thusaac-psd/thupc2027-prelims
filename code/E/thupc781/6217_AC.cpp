#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n;
vector<pair<ll,ll>> a;
string s;
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>n;
	if(n==1) cout<<1<<endl;
	else if(n&1)
	{
		for(ll i=2;i<=(n+1>>1);i++) a.push_back({i,i+(n>>1)-1});
		a.push_back({n+1>>1,n});
		cout<<a.size()<<endl;
		for(auto i:a) cout<<i.first<<' '<<i.second<<endl;
		cin>>s;
		ll cnt=0;
		for(ll i=0;i<s.size()-1;i++) if(s[i]=='1') cnt++;
		if(s.back()=='1') cout<<n-cnt<<endl;
		else cout<<cnt+1<<endl;
	}
	else
	{
		for(ll i=2;i<=(n>>1);i++) a.push_back({i,i+(n>>1)-1});
		a.push_back({(n>>1)+1,n});
		cout<<a.size()<<endl;
		for(auto i:a) cout<<i.first<<' '<<i.second<<endl;
		cin>>s;
		ll cnt=0;
		for(ll i=0;i<s.size()-1;i++) if(s[i]=='1') cnt++;
		if(s.back()=='1') cout<<n-cnt<<endl;
		else cout<<cnt+1<<endl;
	}
}
// 111
//  111
//   111
//    111
//01233210
// 111
//  111
//   111
//0123210