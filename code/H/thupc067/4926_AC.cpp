#include <bits/stdc++.h>
#define LL long long
#define INF_LL (0x3f3f3f3f3f3f3f3f)
static char buf[1000000],*paa=buf,*pd=buf;
static char buf2[1000000],*pp=buf2;
#define getchar() paa==pd&&(pd=(paa=buf)+fread(buf,1,1000000,stdin),paa==pd)?EOF:*paa++
inline void pc(char ch){
	if(pp-buf2==1000000) fwrite(buf2,1,1000000,stdout),pp=buf2;
	*pp++=ch;
}
inline void pcc(){
	fwrite(buf2,1,pp-buf2,stdout);
	pp=buf2;
}
inline int read(void){
	int w=1;
	register int x(0);register char c(getchar());
	while(c<'0'||c>'9'){if(c=='-') w=-1;c=getchar();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return w*x;
}
void write(int x){
	static int sta[20];
	int top=0;
	do{
		sta[top++]=x%10,x/=10;
	}while(x);
	while(top) pc(sta[--top]+48);
}
void we(int x){
	write(x);
	pc('\n');
}

int N,T,a[2000009],hd[2000009],to[4000009],nxt[4000009],k,aa[2000009],bb[2000009],pa[2000009];
void l(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
LL m1[2000009],m2[2000009],m3[2000009],tq[5];int kk;
void cl() {
	kk=0;
}
void jr(LL v) {
	tq[++kk]=v;
	std::sort(tq+1,tq+kk+1);
	std::reverse(tq+1,tq+kk+1);
	if(kk>2) kk=2;
}
LL qv() {
	return tq[1];
}
LL qv2(LL x) {
	if(x==tq[1]) return tq[2];
	return tq[1];
}
void dfs(int n,int f) {
	pa[n]=f;
	m1[n]=std::max(0,-a[n]);
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		dfs(to[i],n);
		m1[n]=std::max(m1[to[i]],m1[n]);
		m1[n]=std::max(m1[to[i]]+a[to[i]]-a[n],m1[n]);
	}
}
void dfs2(int n,int f) {
	cl();
	jr(std::max(0,-a[n]));
	if(f) jr(std::max(m2[n],m2[n]+a[f]-a[n]));
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		jr(std::max(m1[to[i]],m1[to[i]]+a[to[i]]-a[n]));
	}
	m3[n]=qv();
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		m2[to[i]]=qv2(std::max(m1[to[i]],m1[to[i]]+a[to[i]]-a[n]));
	}
	for(int i=hd[n];i;i=nxt[i]) {
		if(to[i]==f) continue;
		dfs2(to[i],n);
	}
}

signed main(void) {
	T=read();
	while(T--) {
		N=read();
		for(int i=1;i<=N;i++) {
			a[i]=read();
			hd[i]=0;
		}
		k=0;
		for(int i=1;i<N;i++) {
			int u=read(),v=read();
			l(u,v),l(v,u);
			aa[i]=u;bb[i]=v;
		}
		dfs(1,0);
		dfs2(1,0);
		long long as=INF_LL;
		for(int i=1;i<=N;i++) {
//			dfs(i,0);
			as=std::min(as,2*m3[i]+a[i]);
		}
		for(int i=2;i<=N;i++) {
//			dfs(aa[i],bb[i]);
//			dfs(bb[i],aa[i]);
			as=std::min(as,std::max(m1[i]+a[i],m2[i]+a[pa[i]])+std::max(m1[i],m2[i]));
		}
		printf("%lld\n",as);
	}
}