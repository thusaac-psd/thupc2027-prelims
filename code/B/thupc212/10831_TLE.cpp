#include <bits/stdc++.h>
using namespace std;
#define ll long long
bool ST;
inline ll read(){
	ll x=0; char ch; bool f=0;
	while(((ch=getchar())<'0'||ch>'9')&&ch!='-') ;
	if(ch=='-') f=1;
	else x=(ch^48);
	while((ch=getchar())>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48);
	return f?-x:x;
}
bool st1;
const int N=1.5e5+55,M=1.5e7+5,mod=1e8+13;
int n,m;
int L[N],R[N];
char a[M],s[M];
#define ull unsigned long long
#define P 19260817
mt19937_64 rd2(time(0));
ull msk[35];

int sf[M];
struct Hash{
	int head[mod+5],tot;
	struct edge{
		int nex;
		ull y;
		int id;
	}e[M];
	int cnt;
	inline int add(ull y){
		int x=(y%mod);
		for(int i=head[x];i;i=e[i].nex){
			if(e[i].y==y) return e[i].id;
		}
		cnt++;
		e[++tot]={head[x],y,cnt}; head[x]=tot;
		return cnt;
	}
	inline int gt(ull y){
		int x=(y%mod);
		for(int i=head[x];i;i=e[i].nex){
			if(e[i].y==y) return e[i].id;
		}
		return 0;
	}
}f1;
inline void re(){
	for(int i=0;i<26;i++){
		msk[i]=rd2();
	}
}
inline void add(int x,int le,int y){
	f1.e[++f1.tot]={f1.head[x],(ull)le,y}; f1.head[x]=f1.tot;
}
bitset<M+N> bz;
int mn=1e9,mx=-1e9;
int dfn[M+N],low[M+N],cdf,st[M+N],top,sc;
int MD;
void tarjan(int x){
	dfn[x]=low[x]=++cdf,st[++top]=x,bz[x]=1;
	if(x<=f1.cnt){
		for(int i=f1.head[x];i;i=f1.e[i].nex){
			int y=f1.e[i].id;
			if(f1.e[i].y<MD) continue;
			if(!dfn[y]){
				tarjan(y);
				low[x]=min(low[x],low[y]);
			}
			else if(bz[y]) low[x]=min(low[x],dfn[y]);
		}
	}
	else{
		for(int i=L[x-f1.cnt];i<=R[x-f1.cnt]-MD+1;i++){
			if(sf[i]){
				int y=sf[i];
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
	for(int i=1;i<=f1.cnt+n;i++){
		bz[i]=0;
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

bool ED;
int main(){
//	freopen("in.txt","r",stdin);
//	printf("%.10lf\n",abs(&ST-&ED)/1024.0/1024);
//	cerr<<"mem: "<<(&st1-&st2)/1024/1024<<"\n";
//	freopen("t1.in","r",stdin);
    re();
	n=read();
	for(int i=1;i<=n;i++){
		char c=getchar();
		while(c<'a'||c>'z') c=getchar();
		int la=0;
		while('a'<=c&&c<='z'){a[++la]=c;c=getchar();}
		L[i]=R[i-1]+1;
		R[i]=R[i-1]+la;
		for(int j=1;j<=la;j++){
			s[R[i-1]+j]=a[j];
		}
		ull s1=0;
		for(int j=L[i];j<=R[i];j++){
			s1=s1*P+msk[s[j]-'a'];
			dfn[j]=f1.add(s1);
		}
	}
	for(int i=1;i<=n;i++){
		ull s1=0,pw=1;
		for(int j=R[i];j>=L[i];j--){
			s1=s1+pw*msk[s[j]-'a'];
			pw=pw*P;
			int t=f1.gt(s1);
			if(t) sf[j]=t,bz[t]=1;
		}
	}
	int l=0,r=R[n];
	for(int i=1;i<=n;i++){
		r=min(r,R[i]-L[i]+1);
	}
    f1.tot=0;
    for(int i=1;i<=f1.cnt;i++) f1.head[i]=0;
	for(int i=1;i<=n;i++){
		for(int j=L[i];j<=R[i];j++){
			if(bz[dfn[j]]) add(dfn[j],j-L[i]+1,f1.cnt+i);
		}
	}
	while(l<=r){
		int mid=(l+r)/2;
		if(ck(mid)) l=mid+1;
		else r=mid-1;
	}
	r=max(r,0);
	printf("%d\n",r);
	return 0;
}
/*
???:
1.??
2.???,????,????
3.
*/