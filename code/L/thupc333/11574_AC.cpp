#include<bits/stdc++.h>

#define len(G) (LL)(G).size()
#define all(G) (G).begin(),(G).end()
#define ar(n) array<LL,n>

using namespace std;

using LL=long long;
using i128=__int128;
using ar=array<LL,2>;
using Poly=vector<LL>;

template<class T>
using ilist=initializer_list<T>;

mt19937_64 rnd(random_device{}());

constexpr LL N=2e3+9,MOD=1e9+7;

LL n,K,t;
LL f[N],c[N],dep[N];
bool can[N];
ar a[N];
Poly G[N];

template<class T>
inline void read(T &x)
{
	x=0;int w=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')w=-1;	c=getchar();}
	while(isdigit(c)){x=x*10+(c^'0');	c=getchar();}
	if(w==-1)	x=-x;
}
template<class T,class... Args>
inline void read(T &x,Args &...args)
{
	read(x),read(args...);
}

LL norm(LL x,LL p=MOD)
{
	return (x%=p)<0?x+p:x;
}
LL add(LL a,LL b,LL p=MOD)
{
	return (a+=b)>=p?a-p:a;
}
LL inc(LL &a,LL b,LL p=MOD)
{
	return a=add(a,b,p);
}
LL sub(LL a,LL b,LL p=MOD)
{
	return (a-=b)<0?a+p:a;
}
LL dec(LL &a,LL b,LL p=MOD)
{
	return a=sub(a,b,p);
}
LL neg(LL x,LL p=MOD)
{
	return sub(0,x,p);
}
LL mul(LL a,LL b,LL p=MOD)
{
	return 1LL*a*b%p;
}
LL mult(LL &a,LL b,LL p=MOD)
{
	return a=mul(a,b,p);
}
LL qpow(LL a,long long b,LL p=MOD)
{
	LL x=a,ans=1;
	while(b)
	{
		if(b&1)	mult(ans,x,p);
		mult(x,x,p);
		b>>=1;
	}
	return ans%p;
}
LL inv(LL a,LL p=MOD)
{
	return qpow(a,p-2,p);
}
LL quo(LL a,LL b,LL p=MOD)
{
	return mul(a,inv(b,p),p);
}

LL add(const ilist<LL> &G,LL p=MOD)
{
	LL ans=0;
	for(auto &x:G)
		inc(ans,x,p);
	return ans;
}
LL mul(const ilist<LL> &G,LL p=MOD)
{
	LL ans=1;
	for(auto &x:G)
		mult(ans,x,p);
	return ans;
}

Poly operator *(const Poly &A,const Poly &B)
{
	Poly C(2);
	for(LL i=0;i<len(A);++i)
		for(LL j=0;j<len(B) && i+j<=1;++j)
			inc(C[i+j],mul(A[i],B[j]));
	return C;
}

void dfs1(LL u,LL fa,LL d)
{
	dep[u]=d;
	for(auto v:G[u])
	{
		if(v==fa)	continue;
		dfs1(v,u,d+1);
	}
}

Poly S;
void dfs2(LL u,LL fa)
{
	S.push_back(u);
	if(can[u] && len(S)>=t)	++c[S.end()[-t]];

	for(auto v:G[u])
	{
		if(v==fa)	continue;
		dfs2(v,u);
	}

	S.pop_back();
}

LL dp(LL u,LL fa)
{
	Poly F={1,0};
	for(auto v:G[u])
	{
		if(v==fa)	continue;
		dp(v,u);
		F=F*Poly{1+c[v],f[v]};
	}

	f[u]=add(F[0],F[1]);
	if(t==0 && can[u])
		mult(f[u],2);
	dec(f[u],1);
	return f[u];
}

void solve()
{
	read(n,K);

	for(LL u=1;u<=n;++u)
		G[u].clear();

	for(LL i=1;i<n;++i)
	{
		LL u,v;
		read(u,v);
		G[u].push_back(v);
		G[v].push_back(u);
	}

	for(LL u=1;u<=n;++u)
		read(a[u][0]),a[u][1]=u;

	sort(a+1,a+n+1);

	LL ans=n;
	if(K>0 || K%2)
	{
		for(LL i=1;i<=n;++i)
		{
			LL s=a[i][1];
			dfs1(s,0,0);

			for(LL j=i+1;j<=n;++j)
			{
				LL v=a[j][1];
				if(a[j][0]-a[i][0] == dep[v]+K)
				{
					inc(ans,1);
				}
			}
		}
	}
	else
	{
		t=-K/2;
		for(LL i=1;i<=n;++i)
		{
			LL s=a[i][1];
			dfs1(s,0,0);

			fill_n(can+1,n,0);
			fill_n(c+1,n,0);
			for(LL j=i+1;j<=n;++j)
			{
				LL u=a[j][1];
				if(a[j][0]==a[i][0]+dep[u]+K)
				{
					can[u]=1;
				}
			}

			S.clear();
			if(t)	dfs2(s,0);
			inc(ans,dp(s,0));

			// for(LL j=1;j<=n;++j)
			// {
			// 	printf("%lld%c",f[a[j][1]]," \n"[j==n]);
			// }
		}
	}

	printf("%lld\n",ans);
}

int main()
{
	LL T;
	read(T);
	while(T--)	solve();
	return 0;
}