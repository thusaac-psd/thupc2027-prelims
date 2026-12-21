#include <iostream>
#include <algorithm>
#include<cmath>
#include<cstring>
#include<cstdio>
#include<cstdlib>
#include<vector>
#include<cassert>
#include<set>
#include<bitset>
#include<unordered_map>
#include <bits/stdc++.h>
#define sqr(x) ((x)*(x))
#define fz1(i,n) for ((i)=1;(i)<=(n);(i)++)
#define fd1(i,n) for ((i)=(n);(i)>=1;(i)--)
#define fz0g(i,n) for ((i)=0;(i)<=(n);(i)++)
#define fd0g(i,n) for ((i)=(n);(i)>=0;(i)--)
#define fz0k(i,n) for ((i)=0;(i)<(n);(i)++)
#define fd0k(i,n) for ((i)=(((long long)(n))-1);(i)>=0;(i)--)
#define fz(i,x,y) for ((i)=(x);(i)<=(y);(i)++)
#define fd(i,y,x) for ((i)=(y);(i)>=(x);(i)--)
#define fzin fz1(i,n)
#define fzim fz1(i,m)
#define fzjn fz1(j,n)
#define fzjm fz1(j,m)
#define ff(c,itr) for (__typeof((c).begin()) itr=(c).begin();itr!=(c).end();++itr)
#define pb push_back
#define mk make_pair
#define rdst(st,len){static char ss[len];scanf(" %s",ss);(st)=ss;}
#define spln(i,n) (i==n?'\n':' ')
#define fac_init(n){fac[0]=fac[1]=inv[1]=fi[0]=fi[1]=1;fz(i,2,n){fac[i]=1ll*fac[i-1]*i%mod;inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;fi[i]=1ll*fi[i-1]*inv[i]%mod;}}
using namespace std;
typedef long long i64;
typedef __int128 i128;
typedef long double f80;
typedef unsigned int u32;
typedef unsigned long long u64;
inline void read(int &x)
{
	char c;int f=1;
	while(!isdigit(c=getchar()))if(c=='-')f=-1;
	x=(c&15);while(isdigit(c=getchar()))x=(x<<1)+(x<<3)+(c&15);
	x*=f;
}
const int N=30300005;
const long long mod=1000000000000000003ll,e=131;
long long inv(long long x)
{
	if(x==1)return x;
	return ((i128)(mod-mod/x))*inv(mod%x)%mod;
}
const long long iv=inv(e);
bool isp(int x)
{
	int i;
	for(i=2;i*i<=x;i++)if(x%i==0)return 0;
	return 1;
}
int n,m,i,j,encounter, waste, sum;
bitset<N> h0,h1;int il[150005],ir[150005];
char ss[15000005];
string a[150005];
int cnt;
struct gr
{
	int hd[N],nxt[N],to[N],tot,res;
	bitset<N> vis;
	void clear()
	{
		int i;fz1(i,cnt)hd[i]=vis[i]=0;tot=0;
		res=1;vis[1]=1;
	}
	int qx[N],l,r;
	void dfs(int x)
	{ 
		vis[x]=1;if(x<=n)res++;
		l=r=1;qx[1]=x;
		while(l<=r){
			x=qx[l++];//cerr<<l<<' '<<r<<' '<<x<<endl;
			for(int i=hd[x];i;i=nxt[i]){
        ++encounter;
        assert(encounter<=4e7);
        if(!vis[to[i]]){
          vis[to[i]]=1;if(to[i]<=n)res++;
          qx[++r]=to[i];
        }
      }
		}
	}
	void link(int x,int y)
	{
//		cerr<<x<<' '<<y<<endl;
		if(vis[y]) return;
    assert(sum <= 1.5e7);
    // if(sum > 1e7) return;
		if(vis[x]){
			dfs(y);return;
		}
		tot++;to[tot]=y;
		nxt[tot]=hd[x];
		hd[x]=tot;
	}
}g1,g2;
long long pw[15000005];
long long hl[150005],hr[150005];
struct hashmap
{
	int hd[500005],nxt[500005],val[500005],tot,p;
	long long key[500005];
	void init(int n)
	{
		p=n*3+1;
    while(!isp(p)||p==131)p++;
    tot=0;int i;
		fz0k(i,p)hd[i]=0;
	}
	int query(long long x)
	{
		int t=x%p,i;
		int sp = 0;
		for(i=hd[t];i;i=nxt[i]){
			assert(++sp <= 10);
			if(key[i]==x) return val[i];
		}
		tot++;key[tot]=x;val[tot]=++cnt;nxt[tot]=hd[t];hd[t]=tot;
		return val[tot];
	}
}h;
//unordered_map<long long,int> mp;
int gid(long long c)
{
/*	if(mp.count(c))return mp[c];
	return mp[c]=++cnt;*/
	return h.query(c);
}
int per[150005];
void solve()
{
	scanf("%d",&n);m=0;
  // n=1e5;
	fz1(i,n){
		per[i]=i;
		scanf(" %s",ss);
		a[i]=ss;
    // for(int j = 1; j <= 150; j++) {
    //   a[i].push_back(j == 75 || j == 76 ? 'a' : 'b');
    // }
		m=max(m,(int)a[i].size());
    sum += a[i].size();
	}
  // a[1] = 'b';
	sort(per+1,per+n+1,[&](int x,int y){return a[x].size()>a[y].size();});
	
	fz1(i,n){
		fz0k(j,a[i].size()){
			hl[i]=((i128)hl[i]*e+a[i][j])%mod;
			hr[i]=((i128)pw[j]*a[i][a[i].size()-1-j]+hr[i])%mod;
		}
	}
	
	g1.clear();g2.clear();
	cnt=n;
	for(j=m;j>=1;j--){
		int k=0;
		while(k<n&&a[per[k+1]].size()>=j) k++;
		h.init(k);
		
		fz1(i,k){
			il[per[i]]=gid(hl[per[i]]);
			ir[per[i]]=gid(hr[per[i]]);
			h0.set(il[per[i]]);
			h1.set(ir[per[i]]);
		}
		fz1(i,k){
			if(h0[il[per[i]]]&&h1[il[per[i]]]) g1.link(per[i],il[per[i]]);
      // else waste++;
			if(h0[ir[per[i]]]&&h1[ir[per[i]]]) g2.link(per[i],ir[per[i]]);
      // else waste++;
		}
		fz1(i,k){
			if(h0[il[per[i]]]&&h1[il[per[i]]]) g2.link(il[per[i]],per[i]);
			if(h0[ir[per[i]]]&&h1[ir[per[i]]]) g1.link(ir[per[i]],per[i]);
		} 
		
    // cout << j << " " << g1.res << " " << g2.res << "\n";
		if(g1.res==n&&g2.res==n){
			printf("%d\n",j);
			return;
		}
		
		fz1(i,k){
			hl[per[i]]=((i128)hl[per[i]]-a[per[i]][j-1]+mod)*iv%mod;
			hr[per[i]]=(((i128)(mod-pw[j-1]))*a[per[i]][a[per[i]].size()-j]+hr[per[i]])%mod;
		}
	}
	puts("0");
}
int main()
{
  srand(time(0));
	//mp.resize(3e7);
//	cerr<<(sizeof(pw)+2*sizeof(g1)+sizeof(mp))/1048576<<endl;
	assert((i128)e*iv%mod==1);
/*	long long p=1e18;
	while(!isp(p))p++;
	cerr<<p<<endl;
	cerr<<isp(mod)<<endl;*/
	pw[0]=1;
	fz1(i,15000002)pw[i]=(i128)pw[i-1]*e%mod;
	int t=1;//read(t);
	while(t--)solve();
  cerr << "enc " << encounter << " waste " << waste << "\n";
  cerr << 1.0 * clock() / CLOCKS_PER_SEC << "\n";
	return 0;
}