#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+10;
int n,m,a[N],b[N],c[N];
vector<int> v[N];
void dfs(int x,int fa){
	vector<int> A,B;
	for(auto y:v[x]){
		if(y==fa) continue;
		dfs(y,x);
		A.push_back(a[y]);
		B.push_back(b[y]);
	}
	sort(A.begin(),A.end());
	sort(B.begin(),B.end());
	if(c[x]>0) b[x]=c[x];
	else a[x]=-c[x];
	if(A.size()==0) return;
	if(A.size()==1){
		if(a[x]<A[0] && b[x]<B[0]){
			int w=min(A[0]-a[x],B[0]-b[x]);
			a[x]+=w;
			b[x]+=w;
		}
		return;
	}
	int len=A.size()-1;
	int X=A[len-1],Y=B[len-1];
	if(a[x]<X){
		b[x]+=X-a[x];
		a[x]+=X-a[x];
	}
	if(b[x]<Y){
		a[x]+=Y-b[x];
		b[x]+=Y-b[x];
	}
	X=A[len]; Y=b[len];
	if(a[x]<X && b[x]<Y){
		int w=min(X-a[x],Y-b[x]);
		a[x]+=w;
		b[x]+=w;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T,x,y;
	cin>>T;
	while(T--){
		int ans=0;
		cin>>n;
		for(int i=1;i<=n;i++) cin>>c[i];
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		for(int i=1;i<=n;i++) ans+=a[i]+b[i];
		for(int i=1;i<=n;i++){
			for(auto y:v[i]){
				if(i<y){
					ans-=min(a[i],a[y])+min(b[i],b[y]);
				}
			}
		}
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			a[i]=b[i]=0;
			v[i].clear();
		}
	}
	return 0;
}