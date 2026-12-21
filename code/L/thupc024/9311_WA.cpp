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
pll d[2005];
ll tk,pos;
void dfsf(ll id,ll sid,ll u,ll f)
{
	d[++pos] = {a[u] - (dis[id][u] - tk),sid};
	for(auto v : e[u]) if(v != f) dfsf(id,sid,v,u);
}
ll countf()
{
	tk = (-k) / 2;
	ll ret = 0;
	for(ll i = 1;i <= n;i++)
	{
		pos = 0;
		for(auto j : e[i]) dfsf(i,j,j,i);
		sort(d + 1,d + 1 + pos);
		ll s1 = 0,s2 = 0,ss = 1,ts = 0;
		for(ll j = 1;j <= pos + 1;j++)
		{
			if(j == 1)
			{
				ts++;
				continue;
			}
			if(j == pos + 1 || d[j].fi != d[j - 1].fi)
			{
				(s2 += s1 * ts) %= mod,s1 += ts,(ss *= ts + 1) % mod;
				//cerr<<i<<j<<"  "<<s1<<s2<<ts<<ss<<endl;
				(ret += ss - 1 - s1 - s2) %= mod;
				s1 = 0,s2 = 0,ss = 1,ts = 1;
			}
			else if(d[j].se != d[j - 1].se)
			{
				(s2 += s1 * ts) %= mod,s1 += ts,(ss *= ts + 1) % mod,ts = 1;
			}
			else
			{
				ts++;
			}
		}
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