#include <bits/stdc++.h>
#pragma GCC optimize(2)
#pragma GCC optimize(3)
using namespace std;
#define ll long long
char buf[1<<23],*P1=buf,*P2=buf,obuf[1<<23],*O=obuf;
#define getchar() (P1==P2&&(P2=(P1=buf)+fread(buf,1,1<<21,stdin),P1==P2)?EOF:*P1++)

inline ll read(){
	ll x=0,y=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') y=-y;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*y;
}
void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) write(x/10);
	putchar('0'+x%10);
}
bool st1;
const int N=1.5e5+55,M=1.5e7+55,mod=1e8+13;
int n,m;
int L[N],R[N];
char a[M],s[M];
#define ull unsigned long long
#define P 19260817
mt19937_64 rd2(random_device{}());
#define ran(l,r) uniform_int_distribution<ll>(l,r)(rd2)
ull msk[35];

int sf[M];
struct Hash{
	int head[mod+5],tot;
	struct edge{
		int nex,id;
		ull y;
		inline edge() {}
		inline edge(int u,int v,ull w) {nex=u,id=v,y=w;}
	}e[M];
	int cnt;
	inline int add(ull y){
		int x=(y%mod);
		for(register int i=head[x];i;i=e[i].nex){
			if(e[i].y==y) return e[i].id;
		}
		cnt++;
		e[++tot]=edge(head[x],cnt,y); head[x]=tot;
		return cnt;
	}
	inline int gt(ull y){
		int x=(y%mod);
		for(register int i=head[x];i;i=e[i].nex){
			if(e[i].y==y) return e[i].id;
		}
		return 0;
	}
}f1;
inline void re(){
	for(int i=0;i<=26;i++){
		msk[i]=ran(1,9e18);
	}
}
inline void add(int x,int le,int y){
	f1.e[++f1.tot]=Hash::edge(f1.head[x],y,le); f1.head[x]=f1.tot;
}
bitset<M+N> bz;
int mn=1e9,mx=-1e9;
int dfn[M+N],low[M+N],cdf,st[M+N],top,sc;
int MD;
void tarjan(int x){
	dfn[x]=low[x]=++cdf,st[++top]=x,bz[x]=1;
	if(mx>=0&&mx!=mn) return;
	if(x<=f1.cnt){
		for(register int i=f1.head[x],y;i;i=f1.e[i].nex){
			y=f1.e[i].id;
			if(f1.e[i].y>=MD){
				if(!dfn[y]){
					tarjan(y);
					low[x]=min(low[x],low[y]);
				}
				else if(bz[y]) low[x]=min(low[x],dfn[y]);
			}
		}
	}
	else{
		for(register int i=L[x-f1.cnt],y;i<=R[x-f1.cnt]-MD+1;i++){
			if(sf[i]){
				y=sf[i];
				if(!dfn[y]){
					tarjan(y);
					low[x]=min(low[x],low[y]);
				}
				else if(bz[y]) low[x]=min(low[x],dfn[y]);
			}
		}
	}
	if(dfn[x]==low[x]){
		int z; sc++;
		do{
			z=st[top]; top--; bz[z]=0; 
            if(f1.cnt+1<=z&&z<=f1.cnt+n){
                mx=max(mx,sc);
                mn=min(mn,sc);
            }
		}while(z^x);
	}
}
inline int ck(int md){
	sc=0; MD=md; cdf=0; mx=-1e9,mn=1e9;
	for(register int i=1;i<=f1.cnt+n;i++){
		dfn[i]=0;
	}
	tarjan(f1.cnt+n);
	if(mx!=mn) return 0;
	for(int i=1;i<=n;i++){
		if(!dfn[f1.cnt+i]) return 0;
	}
	return 1;
}
ll rd(ll l,ll r){		
	ll t=r-l+1;
	return (rd2()%t+t)%t+l;
}
bool st2;
int main(){
	freopen("in.txt","r",stdin);
//	cerr<<"mem: "<<(&st1-&st2)/1024/1024<<"\n";
//	double ST=clock();
//	freopen("t1.in","r",stdin);
    re();
	n=read();
	for(int i=1;i<=n;i++){
//		int la=100;
//		for(int j=1;j<=la;j++) a[j]='a'+ran(0,25);
		int la=0;char c=getchar();
		while(c<'a'||c>'z') c=getchar();
		while('a'<=c&&c<='z'){
			a[++la]=c;
			c=getchar();
		}
		L[i]=R[i-1]+1;
		R[i]=R[i-1]+la;
		ull s1=0,pw=1;
		for(int j=R[i];j>=L[i];j--){
			s[j]=a[j-R[i-1]];
			s1=s1+pw*msk[s[j]-'a'];
			pw=pw*P;
			sf[j]=f1.add(s1);
		}
	}
//	cerr<<(clock()-ST)/1e3<<"\n";
	for(int i=1;i<=n;i++){
		ull s1=0; int t=0;
		for(int j=L[i];j<=R[i];j++){
			s1=s1*P+msk[s[j]-'a'];
			t=f1.gt(s1);
			if(t) dfn[j]=t,bz[t]=1;
		}
	}
//		cerr<<(clock()-ST)/1e3<<"\n";
	int l=0,r=R[n];
	for(int i=1;i<=n;i++){
		r=min(r,R[i]-L[i]+1);
	}
    f1.tot=0;
    for(int i=1;i<=f1.cnt;i++) f1.head[i]=0;
	for(int i=1;i<=n;i++){
		for(int j=L[i];j<=R[i];j++){
			if(!bz[sf[j]]) sf[j]=0;
			if(bz[dfn[j]]) add(dfn[j],j-L[i]+1,f1.cnt+i);
		}
	}
	for(int i=1;i<=f1.cnt;i++) bz[i]=0;
//		cerr<<(clock()-ST)/1e3<<"\n";
	while(l<=r){
		int mid=(l+r)/2;
		if(ck(mid)) l=mid+1;
		else r=mid-1;
	}
	r=max(r,0);
	write(r),putchar('\n');
//		cerr<<(clock()-ST)/1e3<<"\n";
	return 0;
}
/*
???:
1.??
2.???,????,????
3.
*/