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
ll n;
ll e[N<<1],ne[N<<1],h[N],tot;
ll val[N];
ll a[N],b[N];
ll ans;

void dfs(ll u,ll fa){
	a[u]=b[u]=0;
	for(int i=h[u];i!=0;i=ne[i]){
		if(e[i]==fa) continue;
		dfs(e[i],u);
	}
	ll A=0,B=0,C=0,D=0;
	for(int i=h[u];i!=0;i=ne[i]){
		if(e[i]==fa) continue;
		if(a[e[i]]>A) B=A,A=a[e[i]];
		else if(a[e[i]]>B) B=a[e[i]];
	}
	val[u]+=B,a[u]+=B;
	for(int i=h[u];i!=0;i=ne[i]){
		if(e[i]==fa) continue;
		a[e[i]]-=B;
		if(a[e[i]]>0) C=a[e[i]];
	}
	
	A=0,B=0;
	for(int i=h[u];i!=0;i=ne[i]){
		if(e[i]==fa) continue;
		if(b[e[i]]>A) B=A,A=b[e[i]];
		else if(b[e[i]]>B) B=b[e[i]];
	}
	val[u]-=B,b[u]+=B;
	for(int i=h[u];i!=0;i=ne[i]){
		if(e[i]==fa) continue;
		b[e[i]]-=B;
		if(b[e[i]]>0) D=b[e[i]];
	}
	
	ll x=min(C,D);
	a[u]+=x,b[u]+=x;
	C-=x,D-=x;
	
	if(val[u]>0){
		b[u]+=val[u];
		D=max(D-val[u],0ll);
	}
	else{
		a[u]+=-val[u];
		C=max(C+val[u],0ll);
	}
	
	ans+=C+D;
}

void add(ll x,ll y){
	e[++tot]=y,ne[tot]=h[x],h[x]=tot;
}

void solve(){
	n=read();
	for(int i=1;i<=n;i++) h[i]=0;tot=0;
	for(int i=1;i<=n;i++) val[i]=read();
	for(int i=1;i<n;i++){
		ll x=read(),y=read();
		add(x,y),add(y,x);
	}
	ans=0;
	dfs(1,0);
	ans+=a[1]+b[1];
	write(ans),putchar('\n');
}

int main(){
	ll T=read();
	while(T--) solve();
	return 0;
}