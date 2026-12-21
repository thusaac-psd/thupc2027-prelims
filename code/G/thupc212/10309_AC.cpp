#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1000010;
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
struct edge{
	ll x,y,z;
	ll flag;
}a[N];

ll n,m,S,K;
ll e[N<<1],ne[N<<1],h[N],tot,l[N<<1];
ll b[N];

ll s1[N],s2[N];
ll fa[N];
ll fnd(ll x){return fa[x]==x?x:fa[x]=fnd(fa[x]);}

ll ans;

void dfs(ll u,ll fa){
	s1[u]=1;
	for(int i=h[u];i!=0;i=ne[i]){
		if(s1[e[i]]) continue;
		dfs(e[i],u);
	}
}

void dfs2(ll u,ll fa){
	s2[u]=1;
	for(int i=h[u];i!=0;i=ne[i]){
		if(s1[e[i]]) a[l[i]].flag=1;
		if(s2[e[i]]) continue;
		dfs2(e[i],u);
	}
}

void add(ll x,ll y,ll z){
	e[++tot]=y,ne[tot]=h[x],h[x]=tot,l[tot]=z;
}	

int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++) a[i].x=read(),a[i].y=read(),a[i].z=read();
	S=read(),K=read();
	for(int i=1;i<=K;i++) b[i]=read(),s1[b[i]]=1;
	
	for(int i=1;i<=m;i++) add(a[i].y,a[i].x,i);
	for(int i=1;i<=K;i++) dfs(b[i],0);
	
	for(int i=1;i<=n;i++) h[i]=0;tot=0;
	for(int i=1;i<=m;i++) add(a[i].x,a[i].y,i);
	
	dfs2(S,0);
	
	for(int i=1;i<=n;i++) fa[i]=i;
	for(int i=1;i<K;i++) fa[fnd(b[i])]=fnd(b[i+1]);
	
	sort(a+1,a+m+1,[&](edge x,edge y)->bool{return x.z>y.z;});
	for(int i=1;i<=m;i++){
		if(a[i].flag){
//			cout<<a[i].x<<" "<<a[i].y<<" 114514\n";
			if(fnd(a[i].x)!=fnd(a[i].y)) fa[fnd(a[i].x)]=fnd(a[i].y);
			else ans+=a[i].z;
		}
	}
	write(ans),putchar('\n');
	return 0;
}