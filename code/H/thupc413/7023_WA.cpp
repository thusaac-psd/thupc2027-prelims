#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define db double
inline ll read(){
	char ch=getchar(); ll a=0; int fg=0;
	while(ch>'9'||ch<'0') {	if(ch=='-') fg=1;ch=getchar();	}
	while('0'<=ch&&ch<='9') a=(a<<1)+(a<<3)+(ch^48),ch=getchar();
	if(fg) a=-a; return a;
}
#define mod 998244353
#define MAXN 2000010
int n,m;
ll a[MAXN];
vector<int> ver[MAXN];
void add(int u,int v){
	ver[u].push_back(v);
}
ll mx[MAXN],mn[MAXN],f[MAXN];
void dfs(int u,int fa){
	int v1=0,v2=0;
	for(int v:ver[u]){
		if(v==fa) continue ;
		dfs(v,u);
		if(mx[v1]<mx[v]) v1=v;
		if(mn[v2]>mn[v]) v2=v;
	}
	//cout<<v1<<' '<<mx[v1]<<' '<<v2<<' '<<mn[v2]<<endl;
	ll mxx=0,mnn=0,f1=0,f2=0;
	for(int v:ver[u]){
		if(v==fa) continue ;
		if(v1==v) f1+=f[v];
		else f1+=f[v]-mx[v],mxx=max(mxx,mx[v]);

		if(v2==v) f2+=f[v];
		else f2+=f[v]+mn[v],mnn=min(mnn,mn[v]);
	}
	//cout<<f1<<' '<<f2<<endl;
	if(v1==0){
		//f1=abs(a[u]),f2=abs(a[u]);
		if(a[u]>0) f1=a[u],f2=1e18;
		else if(a[u]<0) f2=-a[u],f1=1e18;
		else f1=f2=0;
	}
	else 
	{
		//f1+=abs(mxx-a[u]),f2+=abs(a[u]-mnn);
		if(mxx>a[u]) f1+=mxx-a[u];
		else if(a[u]>mx[v1]) f1+=a[u]-mx[v1];

		if(mnn<a[u]) f2+=a[u]-mnn;
		else if(a[u]<mn[v2]) f2+=mn[v2]-a[u];
	}
	//cout<<mxx<<' '<<mnn<<endl;
	//cout<<f1<<' '<<f2<<endl;
	//cout<<f1<<' '<<f2<<endl;
	mn[u]=mx[u]=0;
	if(f1<f2){
		f[u]=f1;
		//mx[u]=max(mxx,a[u]),mn[u]=min(0ll,a[u]-max(mxx,a[u]));
		if(mxx>=a[u]) mx[u]=mxx,mn[u]=a[u]-mxx;
		else if(a[u]>mx[v1]) mx[u]=a[u],mn[u]=0;
	}
	else if(f2<f1){
		f[u]=f2;
		//mn[u]=min(a[u],mnn),mx[u]=max(0ll,min(a[u],mnn)-a[u]);
		if(mnn<=a[u]) mn[u]=mnn,mx[u]=a[u]-mnn;
		else if(a[u]<mn[v2]) mn[u]=a[u],mx[u]=0;
	}
	else {
		f[u]=f1;
		//mx[u]=max(mxx,a[u]),mn[u]=min(mnn,a[u]);
		//mx[u]=max(mx[u],min(a[u],mnn)-a[u]),mn[u]=min(mn[u],a[u]-max(mxx,a[u]));
		if(mxx>=a[u]) mx[u]=mxx,mn[u]=a[u]-mxx;
		else if(a[u]>mx[v1]) mx[u]=a[u],mn[u]=0;

		if(mnn<=a[u]) mn[u]=min(mnn,mn[u]),mx[u]=max(mx[u],a[u]-mnn);
		else if(a[u]<mn[v2]) mn[u]=min(mn[u],a[u]);
	}
	//cout<<u<<' '<<f[u]<<' '<<mx[u]<<' '<<mn[u]<<endl;
}
void init(){
	for(int i=1;i<=n;i++) ver[i].clear();
}
void MAIN(){
	mx[0]=-1,mn[0]=1;
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v),add(v,u);
	}
	dfs(1,0);
	printf("%lld\n",f[1]);
	init();
}
signed main(){
	//#ifdef freopen_flag
//	freopen("test.in","r",stdin);
	//#endif
	int _T=1;
	_T=read();
	while(_T--) MAIN();
	return 0;
}