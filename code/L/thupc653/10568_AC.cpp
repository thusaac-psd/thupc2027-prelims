#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e3+5,P=1e9+7;
int T,n,k,r,x,y,cnt,ans;
int a[N],o[N],id[N],fa[N],d[N],st[N],c[N],b[N],s[N],f[N],iv[N],q[N],e[N];
vector<int>g[N];
bool cmp(int x,int y){
	if(a[x]!=a[y])return a[x]<a[y];
	return x<y;
}
void dfs(int x,int fx){
	fa[x]=fx;
	d[x]=d[fx]+1;
	st[d[x]]=x;
	id[++cnt]=x;
	if(r&&d[x]>=r)c[x]=st[d[x]-r+1];
	for(auto sx:g[x]){
		if(sx==fx)continue;
		dfs(sx,x);
	}
}
void sol0(int x){
	f[x]=1;
	for(int i=2;i<=n;i++){
		int y=id[i];
		f[y]=f[fa[y]];
		if(a[y]-a[x]==d[y]){
			ans+=f[y];
			f[y]=f[y]*2%P;
		}
	}
}
void sol(int x,int t){
	int m=0;
	for(int i=1;i<=n;i++)b[i]=0,s[i]=1;
	for(int i=t+1;i<=n;i++){
		int y=o[i];
		if(a[y]-a[x]!=d[y]+k)continue;
		int j=c[y],p=fa[j];
		e[y]=s[p]*iv[b[j]+1]%P;
		b[j]++;
		s[p]=e[y]*(b[j]+1)%P;
		q[++m]=y;
	}
	f[x]=1;
	for(int i=2;i<=n;i++){
		int y=id[i],p=fa[y];
		f[y]=f[p]*s[p]%P*iv[b[y]+1]%P;
	}
	for(int i=1;i<=m;i++){
		int y=q[i],p=fa[c[y]];
		ans+=f[p]*e[y]%P;
	}
}
signed main(){
    cin.tie(0);cout.tie(0);ios::sync_with_stdio(0);
    iv[1]=1;
    for(int i=2;i<N;i++)iv[i]=(P-P/i)*iv[P%i]%P;
    cin>>T;
    while(T--){
    	cin>>n>>k;
    	for(int i=1;i<=n;i++)g[i].clear();
    	for(int i=1;i<n;i++){
    		cin>>x>>y;
    		g[x].push_back(y);
    		g[y].push_back(x);
		}
		for(int i=1;i<=n;i++){
			cin>>a[i];
			o[i]=i;
		}
		sort(o+1,o+n+1,cmp);
		ans=n;d[0]=-1,r=0;
		if(k<0&&k%2==0)r=-k/2;
		for(int t=1;t<n;t++){
			x=o[t];cnt=0;
			dfs(x,0);
			if(k==0)sol0(x);
			else if(r)sol(x,t);
			else{
				for(int i=t+1;i<=n;i++){
					y=o[i];
					if(a[y]-a[x]==d[y]+k)ans++;
				}
			}
			ans%=P;
		}
		cout<<ans<<'\n';
	}
    return 0;
}