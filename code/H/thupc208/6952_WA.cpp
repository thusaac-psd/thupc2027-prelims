#include <bits/stdc++.h>
using namespace std;
#define N 2000050
int u[N<<1],v[N<<1],nxt[N<<1],a[N],head[N],n,i,l[N],r[N],id,fa[N];
long long b[N],c[N],d[N],e[N],f[N];
inline int rd()
{
	char ch=getchar();
	int pd=1;
	while (ch<'0'||ch>'9'){
		if (ch=='-') pd=-1;
		ch=getchar();
	}
	int wtf=0;
	while (ch>='0' && ch<='9') wtf=(wtf<<3)+(wtf<<1)+ch-'0',ch=getchar();
	return wtf*pd;
}
inline void init(int x,int y)
{
	nxt[y]=head[x];
	head[x]=y;
}
inline long long myabs(int x)
{
	return x>0?x:(-x);
}
void dfs(int nw,int lst,long long x)
{
	fa[nw]=lst;
	l[nw]=++id;
	long long wtf=a[nw]-a[lst];
	if (x==0||x*(x-wtf)<0) b[nw]=x-wtf;else b[nw]=0;
	if (b[nw]>0) c[nw]=b[nw],d[nw]=0;
	else c[nw]=0,d[nw]=-b[nw];
	c[nw]+=c[lst];
	d[nw]+=d[lst];
	x-=wtf;
	for (int ii=head[nw];ii;ii=nxt[ii]) if (v[ii]!=lst) dfs(v[ii],nw,x);
	r[nw]=id;
}
void dfs2(int nw,int lst)
{
	e[nw]+=e[lst];
	f[nw]+=f[lst];
	for (int ii=head[nw];ii;ii=nxt[ii]) if (v[ii]!=lst) dfs2(v[ii],nw);
}
int main()
{
	int t=rd();
	while (t--){
		id=0;
		n=rd();
		for (i=1;i<=n;i++) a[i]=rd(),head[i]=0;
		for (i=1;i<n;i++) u[i]=rd(),v[i]=rd(),nxt[i]=0;
		for (i=1;i<n;i++) u[i+n]=v[i],v[i+n]=u[i],nxt[i+n]=0;
		for (i=1;i<n;i++) init(u[i],i),init(v[i],i+n);
		dfs(1,0,0);
		int p1=0,p2=0,se1=0,se2=0;
		for (i=1;i<=n;i++){
			if (c[i]>c[p1]||(c[i]==c[p1]&&l[i]>l[p1])) p1=i;
			if (d[i]>d[p2]||(d[i]==d[p2]&&l[i]>l[p2])) p2=i;
		}
		for (i=1;i<=n;i++) if (b[i]>0) e[i]=b[i],f[i]=0;
		else e[i]=0,f[i]=-b[i];
		int x1=p1,x2=p2;
		while (x1) e[x1]=0,x1=fa[x1];
		while (x2) f[x2]=0,x2=fa[x2];
		dfs2(1,0);
		for (i=1;i<=n;i++){
			if (e[i]>e[se1]) se1=i;
			if (f[i]>f[se2]) se2=i;
		}
		long long mx=max(c[p1],d[p2]),se;
		if (mx==c[p1]) se=max(e[se1],d[p2]);
		else se=max(c[p1],f[se2]);
		printf("%lld\n",se+mx);
	}
	return 0;
}
