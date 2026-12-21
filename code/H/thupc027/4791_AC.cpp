#include<bits/stdc++.h>
#define ll long long
#define N 2000005
using namespace std;
inline char nc(){
	static char buf[1000000],*p=buf,*q=buf;
	return p==q&&(q=(p=buf)+fread(buf,1,1000000,stdin),p==q)?EOF:*p++;
}
inline ll read(){
	ll res = 0,w = 1;
	char c = nc();
	while(c<'0'||c>'9')w=(c=='-'?-1:w),c=nc();
	while(c<='9'&&c>='0')res=res*10+c-'0',c=nc();
	return res*w;
}
ll T,n,i,a[N],la[N],ne[N<<1],to[N<<1],et,x,y,ans,f[N],g[N],b[N],c[N];
inline void merge(ll x,ll y){
    et++,ne[et]=la[x],la[x]=et,to[et]=y;
    et++,ne[et]=la[y],la[y]=et,to[et]=x;
}
inline void dfs(ll x,ll fa){
    f[x]=0,g[x]=0;
    for(ll i=la[x];i;i=ne[i]){
        if(to[i]!=fa){
            dfs(to[i],x);
            if(f[to[i]]>f[x]) g[x]=f[x],f[x]=f[to[i]];
            else g[x]=max(g[x],f[to[i]]);
            if(g[to[i]]>f[x]) g[x]=f[x],f[x]=g[to[i]];
            else g[x]=max(g[x],g[to[i]]);
        }
    }
    ll temp1=b[x]-b[fa],temp2=c[x]-c[fa];
    f[x]+=max(temp1,temp2),g[x]+=min(temp1,temp2);
}
int main(){
    T=read();
    while(T--){
        n=read(),ans=0;
        for(i=1;i<=n;i++) a[i]=read(),b[i]=max(a[i],0ll),c[i]=max(-a[i],0ll);
        for(i=1;i<n;i++) x=read(),y=read(),merge(x,y);
        dfs(1,0);
        printf("%lld\n",max(f[1],0ll)+max(g[1],0ll));
        et=0;
        for(i=1;i<=n;i++) la[i]=0;
    }
    return 0;
}