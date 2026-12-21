#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+10;
int n,m,ans,a[N],b[N],c[N];
vector<int> v[N];
void dfs(int x,int fa){
	int mxa=0,mxb=0;
	for(auto y:v[x]){
		if(y==fa) continue;
		dfs(y,x);
		if(a[y]>a[x]){
			mxa=a[x];
			a[x]=a[y];
		}else mxa=max(mxa,a[y]);
		
		if(b[y]>b[x]){
			mxb=b[x];
			b[x]=b[y];
		}else mxb=max(mxb,b[y]);
	}
	
	int t=min(a[x]-mxa,a[x]+c[x]-b[x]);
	if(t>0) a[x]-=t,ans+=t;
	t=min(b[x]-mxb,b[x]-c[x]-a[x]);
	if(t>0) b[x]-=t,ans+=t;
	
	b[x]=max(b[x],a[x]+c[x]);
	a[x]=max(a[x],b[x]-c[x]);
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T,x,y;
	cin>>T;
	while(T--){
		cin>>n; ans=0;
		for(int i=1;i<=n;i++) cin>>c[i];
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans+a[1]+b[1]<<'\n';
		for(int i=1;i<=n;i++){
			a[i]=b[i]=0;
			v[i].clear();
		}
	}
	return 0;
}