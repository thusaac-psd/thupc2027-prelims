#include<bits/stdc++.h>
#include<quadmath.h>
using namespace std;
#define int long long
#define ll __int128
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define PII pair<int,int> 
#define mkp make_pair
#define fp(x,s,t,p) for(int x=s;x<=t;x+=p)
#define YES (cout << "YES\n")
#define NO (cout << "NO\n")
#define fi first
#define se second
#define pb push_back
#define all(v) (v).begin(),(v).end()
#define sxh while(1)
#define nxperm next_permutation
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
int ra(int l,int r){return uniform_int_distribution<int>(l,r)(rng);}
double RA(double l,double r){return uniform_real_distribution<double>(l,r)(rng);}
inline ll read()
{
    ll x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*f;
}
void write(ll x)
{
    if(x<0)putchar('-'),x=-x;
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
template<typename T>
inline void _out_one(const T&x)
{
    using U=decay_t<T>;
    if constexpr(is_same_v<U,string>||is_same_v<U,const char*>||is_same_v<U,char*>)cout<<x;
    else if constexpr(is_same_v<U,char>)putchar(x);
    else if constexpr(is_floating_point_v<U>)cout<<x;
    else write(x);
}
template<typename... Args>
void out(Args&&... args)
{
    (_out_one(args),...);
}
template<typename T>
inline void _in_one(T&x)
{
    if constexpr(is_same_v<T,string>||is_same_v<T,char>||is_floating_point_v<T>)cin>>x;
    else x=read();
}
template<typename... Args>
void in(Args&... args)
{
    (_in_one(args),...);
}
const int mod=998244353;
int qp(int x,int y){int r=1;while(y){if(y&1)r=r*x%mod;x=x*x%mod;y>>=1;}return r;}
struct matrix
{
    int a[15][15],n,m;
    matrix operator*(const matrix&x)const
    {
        matrix ans;ans.n=n;ans.m=x.m;
        for(int i=1;i<=n;i++)for(int j=1;j<=x.m;j++)ans.a[i][j]=0;
        for(int i=1;i<=n;i++)for(int k=1;k<=m;k++)
        {
            if(!a[i][k])continue;
            for(int j=1;j<=x.m;j++)ans.a[i][j]=(ans.a[i][j]+a[i][k]*x.a[k][j])%mod;
        }
        return ans;
    }
};
matrix qmp(matrix a,int b)
{
    matrix p;p.n=p.m=a.n;
    for(int i=1;i<=p.n;i++)for(int j=1;j<=p.m;j++)p.a[i][j]=(i==j);
    while(b){if(b&1)p=p*a;a=a*a;b>>=1;}return p;
}
void solve()
{
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++)cout<<i+1<<" "<<n-m+i<<'\n';
	cout.flush();
	string s;
	cin>>s;
	int L=-1,R=-1;
	for(int i=0;i<s.size();i++)
	{
		if(s[i]=='1')
		{
			if(L==-1)L=i;
			R=i;
		}
	}
	if(L==-1)cout<<1<<endl;
	else
	{
		if(!L)cout<<R+2<<endl;
		else cout<<L+n-m+1<<endl;
	}
}
signed main()
{
    int T=1;
    //in(T);
    while(T--)solve();
    return 0;
}