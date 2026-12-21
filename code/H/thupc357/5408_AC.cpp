#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
// namespace Fast_IO{
// 	int read(){
// 		int x=0;bool f=0;char c=getchar();
// 		while(!isdigit(c)){if(c=='-')f=1;c=getchar();}
// 		while(isdigit(c))x=x*10+(c^48),c=getchar();
// 		return f?-x:x;
// 	}
// 	void write(int x){
// 		if(x<0)putchar('-'),x=-x;
// 		if(x>9)write(x/10);
// 		putchar(x%10+48);
// 		return;
// 	}
// }using namespace Fast_IO;
const int N=2e6+5;
const int inf=1e18;
int n,ans;
array<int,N> a,fa,sz;
array<vector<int>,N> g;
array<array<int,N>,3> f;
int calc(int bs,int s,int cnt,const vector<int>& w){
	int op=2+cnt-s;
	if(op>0)	return bs;
	int res=bs,pre=0;
	for(int i=0;i<w.size();){
		int x=w[i];
		res+=op*(x-pre);
		int cnt=0;
		while(i<w.size()&&w[i]==x)
			cnt++,i++;
		op+=cnt;
		pre=x;
		if(op>=0)	return res;
	}
	return res;
}
void dfs(int u){
	sz[u]=1;
	int cnt=0,bs=0;
	vector<int> w;
	for(int v:g[u]){
		if(v==fa[u])	continue;
		fa[v]=u;
		dfs(v);
		sz[u]+=sz[v];
		bs+=max(f[0][v],max(f[1][v],f[2][v]));
		int t1=f[0][v]-f[1][v];
		int t2=f[1][v]-f[2][v];
		if(t1>0){
			cnt-=2;
			w.push_back(t1);
		}
		else	if(t2>0)
			cnt--;
		if(t2>0)
			w.push_back(t2);
	}
	sort(w.begin(),w.end());
	array<int,3> m{0};
	m[0]=calc(bs,0,cnt,w);
	if(u==1){
		ans=abs(a[u])+m[0];
		return;
	}
	m[1]=calc(bs,1,cnt,w);
	m[2]=calc(bs,2,cnt,w);
	int l=max(0ll,a[fa[u]])-max(0ll,a[u]);
	int r=max(0ll,-a[fa[u]])-max(0ll,-a[u]);
	if(l>r)	swap(l,r);
	f[0][u]=abs(a[u])-abs(a[fa[u]])+m[0];
	f[1][u]=abs(a[u])-abs(a[fa[u]])+m[1]+r;
	f[2][u]=abs(a[u])-abs(a[fa[u]])+m[2]+l+r;
	return;
}
signed Main(){
	cin>>n;
	ans=0;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=n;i++)
		g[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1);
	cout<<ans<<endl;
	return 0;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	// freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
	clock_t Start=clock();
	int Tc,T;
	cin>>T;
	while(T--)
		Main();
	// flush();
	cerr<<(double)(clock()-Start)/CLOCKS_PER_SEC<<endl;
	return 0;
}