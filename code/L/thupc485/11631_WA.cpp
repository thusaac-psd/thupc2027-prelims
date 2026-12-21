//https://www.cnblogs.com/skylineidolon/p/9134026.html
//https://www.cnblogs.com/skylineidolon/p/17029299.html
#include<bits/stdc++.h>
#define ll   long long
#define pb   emplace_back
#define mp   make_pair
#define orz  1000000007
#define fi   first
#define se   second
using namespace std;
int T,n,m,k,a[2005],R;
int ny[2005];
vector<int> v[2005];
int dis[2005][2005];
int st[2005];
int s[2005];
ll f[2005],g[2005];
ll ans;
ll fp(ll x,int k=orz-2){
	ll a=1;
	while(k){
		if(k&1)(a*=x)%=orz;
		k>>=1;
		(x*=x)%=orz;
	}
	return a;
}
void getdis(int x,int y,int d){
	dis[R][x]=d;
	for(int z:v[x])if(z!=y)getdis(z,x,d+1);
}
void sol0(int x,int y,ll o){
	if(mp(a[x],x)>mp(a[R],R)&&a[x]-a[R]==dis[R][x]+k){
		ans+=o;
		o=o*2ll%orz;
	}
	for(int z:v[x])if(z!=y)sol0(z,x,o);
}
void dfs(int x,int y,int d){
	st[d]=x;
	if(mp(a[x],x)>mp(a[R],R)&&a[x]-a[R]==dis[R][x]+k){
		if(d>=m)++s[st[d-m+1]];
	}
	for(int z:v[x])if(z!=y)dfs(z,x,d+1);
	for(int z:v[x])if(z!=y)s[x]+=s[z];
	f[x]=1;
	for(int z:v[x])if(z!=y)f[x]=f[x]*(s[z]+1)%orz;
}
void sol(int x,int y,int d,ll o){
	st[d]=x;
	if(mp(a[x],x)>mp(a[R],R)&&a[x]-a[R]==dis[R][x]+k){
		ans+=o*g[st[d-m]];
		ans%=orz;
	}
	if(d>=m*2+1){
		o=o*f[st[d-m]]%orz*ny[s[st[d-m+1]]+1]%orz;
	}
	if(d>=m*2+1){
		o=o*f[st[d-m]]%orz*ny[s[st[d-m+1]]+1]%orz;
	}
	for(int z:v[x])if(z!=y)sol(z,x,d+1,o);
	g[y]=g[y]*(s[x]+1)%orz;
}
int main(){
	for(int i=1;i<=2002;++i)ny[i]=fp(i);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>T;
    while(T--){
    	ans=0;
    	cin>>n>>k;
    	for(int i=1;i<=n;++i)v[i].clear();
    	for(int i=1;i<n;++i){
    		int x,y;
    		cin>>x>>y;
    		v[x].pb(y);
    		v[y].pb(x);
    	}
    	for(int i=1;i<=n;++i)cin>>a[i];
    	for(int i=1;i<=n;++i){
    		R=i;
    		getdis(i,0,0);
    	}
    	if(k>0||k<-2*n||(-k)%2==1){
    		ans=n;
    		for(int i=1;i<n;++i){
    			for(int j=i+1;j<=n;++j)if(abs(a[i]-a[j])==dis[i][j]+k)++ans;
    		}
    		cout<<ans<<'\n';
    		continue;
    	}
    	if(k==0){
    		ans=n;
    		for(int i=1;i<=n;++i){
    			R=i;
    			sol0(i,0,1);
    		}
    		ans=(ans%orz+orz)%orz;
    		cout<<ans<<'\n';
    		continue;
    	}
    	ans=n;
    	m=(-k)/2;
    	for(int i=1;i<=n;++i){
    		R=i;
    		memset(s,0,sizeof(s));
    		for(int j=1;j<=n;++j)g[j]=1;
    		dfs(i,0,1);
    		sol(i,0,1,1);
    	}
    	ans=(ans%orz+orz)%orz;
    	cout<<ans<<'\n';
    }
    return 0;
}
