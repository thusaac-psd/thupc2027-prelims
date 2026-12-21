#include<bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
#define fi first
#define se second
#define ld long double
#define INF 0x7f7f7f7f7f7f7f7f
using namespace std;
const ll mod = 1000000007;
/*ll qpow(ll A,ll B)
{
	ll ret = 1;
	while(B)
	{
		if(B & 1) ret = ret * A % mod;
		A = A * A % mod,B >>= 1;
	}
	return ret;
}*/
ll n,k,a[2005],ba[2005],b[2005],dis[2005][2005],pw[2005];
vector<ll> e[2005];
void dfsd(ll id,ll u,ll f)
{
	if(!f) dis[id][u] = 0;
	else dis[id][u] = dis[id][f] + 1;
	for(auto v : e[u]) if(v != f) dfsd(id,v,u);
}
ll count2()
{
	ll ret = 0;
	for(ll i = 1;i <= n;i++)
		for(ll j = i + 1;j <= n;j++)
			if(dis[i][j] + k == abs(a[i] - a[j])) ret++;
	return ret;
}
void dfsl(ll id,ll u,ll f,ll cnt,ll &ret)
{
	if(u != id && dis[id][u] == (a[u] - a[id]))
	{
		cnt++;
		(ret += pw[cnt - 2] - 1) %= mod;
	}
	for(auto v : e[u]) if(v != f) dfsl(id,v,u,cnt,ret);
}
ll countl()
{
	ll ret = 0;
	for(ll i = 1;i <= n;i++)
		dfsl(i,i,0,1,ret);
	return (ret % mod + mod) % mod;
}
map<ll,ll> dp0,dp1,dp2,dp3,c0,c1,c2;
ll tk,td[2005],pos;
void dfsf(ll id,ll u,ll f)
{
	if(dis[id][u] == tk) c0[a[u]]++;
	else if(dis[id][u] > tk)
		c1[a[u] - (dis[id][u] - tk)]++,c2[a[u] + (dis[id][u] - tk)]++;
	for(auto v : e[u]) if(v != f) dfsf(id,v,u);
}
ll countf()
{
	tk = (-k) / 2;
	ll ret = 0;
	for(ll i = 1;i <= n;i++)
	{
		dp0.clear(),dp1.clear(),dp2.clear(),dp3.clear();
		ll ss = 0;
		//cerr<<"       "<<i<<endl;
		for(auto j : e[i])
		{
			c0.clear(),c1.clear(),c2.clear();
			dfsf(i,j,i);
			for(auto g : c0)
			{
				(ss += g.se) %= mod;
				if(!dp0[g.fi]) dp0[g.fi] = 1;
			}
			for(auto g : c1)
			{
				(ss += g.se) %= mod;
				if(!dp0[g.fi]) dp0[g.fi] = 1;
			}
			for(auto g : c2)
			{
				(ss += g.se) %= mod;
				if(!dp0[g.fi]) dp0[g.fi] = 1;
			}
			for(auto g : c0)
				(dp3[g.fi] *= g.se + 1) %= mod;
			for(auto g : c1)
				(dp3[g.fi] += dp2[g.fi] * g.se) %= mod;
			for(auto g : c2)
				(dp3[g.fi] += dp1[g.fi] * g.se) %= mod;
			for(auto g : c0)
				(dp1[g.fi] *= g.se + 1) %= mod;
			for(auto g : c0)
				(dp2[g.fi] *= g.se + 1) %= mod;
			for(auto g : c1)
				(dp1[g.fi] += dp0[g.fi] * g.se) %= mod;
			for(auto g : c2)
				(dp2[g.fi] += dp0[g.fi] * g.se) %= mod;
			for(auto g : c0)
				(dp0[g.fi] *= g.se + 1) %= mod;
			/*if(i == 3)
			{
				
			for(auto g : dp0)
				cerr<<g.fi<<g.se<<endl;
			cerr<<endl;
			for(auto g : dp1)
				cerr<<g.fi<<g.se<<endl;
			cerr<<endl;
			for(auto g : dp2)
				cerr<<g.fi<<g.se<<endl;
			cerr<<endl;
			for(auto g : dp3)
				cerr<<g.fi<<g.se<<endl;
			cerr<<endl;
			cerr<<endl;
			cerr<<endl;
			}*/
		}
		for(auto g : dp0)
			(ret += g.se - 1) %= mod;
		for(auto g : dp1)
			(ret += g.se) %= mod;
		for(auto g : dp2)
			(ret += g.se) %= mod;
		for(auto g : dp3)
			(ret += g.se) %= mod;
		//cerr<<ret<<endl;
		//cerr<<ss<<endl;
		(ret -= ss) %= mod;
	}
	for(ll i = 1;i <= n;i++)
		for(ll j = i + 1;j <= n;j++)
			if(dis[i][j] + k == abs(a[i] - a[j]))
			{
				(ret -= dis[i][j] + k + 1) %= mod;
			}
	return (ret % mod + mod) % mod;
}
void solve()
{
	scanf("%lld%lld",&n,&k);
	for(ll i = 1;i <= n;i++) e[i].clear(),e[i].shrink_to_fit();
	for(ll i = 1;i < n;i++)
	{
		ll u,v;
		scanf("%lld%lld",&u,&v);
		e[u].push_back(v),e[v].push_back(u);
	}
	for(ll i = 1;i <= n;i++) scanf("%lld",&a[i]),ba[i] = a[i];
	sort(ba + 1,ba + 1 + n);
	for(ll i = 1;i <= n;i++) b[i] = lower_bound(ba + 1,ba + 1 + n,a[i]) - ba;
	for(ll i = 1;i <= n;i++) dfsd(i,i,0);
	ll ans = 0;
	(ans += n + count2()) %= mod;
	if(k == 0) (ans += countl()) %= mod;
	if(k < 0 && ((-k) % 2 == 0)) (ans += countf()) %= mod;
	printf("%lld\n",ans);
}
int main()
{
	ll T;
	scanf("%lld",&T);
	pw[0] = 1;
	for(ll i = 1;i <= 2001;i++) pw[i] = pw[i - 1] * 2 % mod;
	while(T--) solve();
	return 0;
}