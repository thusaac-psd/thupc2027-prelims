#include<bits/stdc++.h>
#define ll long long
#define ld long double
#define INF 0x7f7f7f7f7f7f7f7f
using namespace std;
const ll mod = 1000000007,rv2 = 500000004;
ll qpow(ll A,ll B)
{
	ll ret = 1;
	while(B)
	{
		if(B & 1) ret = ret * A % mod;
		A = A * A % mod,B >>= 1;
	}
	return ret;
}
ll n,k,a[2005],ba[2005],b[2005],dis[2005][2005],c[2005],pw[2005];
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
		(ret += pw[cnt - 2] + mod - 1) %= mod;
	}
	for(auto v : e[u]) if(v != f) dfsl(id,v,u,cnt,ret);
}
ll countl()
{
	ll ret = 0;
	for(ll i = 1;i <= n;i++)
		dfsl(i,i,0,1,ret);
	return ret;
}
ll countf()
{
	ll tk = (-k) / 2,ret = 0;
	for(ll i = 1;i <= n;i++)
	{
		memset(c,0,sizeof c);
		for(ll j = 1;j <= n;j++)
			if(dis[i][j] == tk) c[b[j]]++;
		for(ll j = 1;j <= n;j++)
			if(c[j] > 2)
				(ret += pw[c[j]] - 1 - c[j] - c[j] * (c[j] - 1) / 2) %= mod;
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
	ll ans = (n + count2()) % mod;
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