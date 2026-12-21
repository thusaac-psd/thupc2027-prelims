#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e6+5,mod=998244353; 
int t,n,l[maxn],r[maxn],a[maxn],in[maxn],f[maxn],rr[maxn],ll[maxn],pre[maxn];
queue<int>q;
vector<int>v[maxn];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0); 
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++) cin>>a[i],in[i]=l[i]=r[i]=0,v[i].clear(),f[i]=0,a[i]*=-1,ll[i]=rr[i]=0;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
			in[x]++,in[y]++;
		}
		if(n==1){
			cout<<abs(a[1])<<'\n';
			continue;
		}
		int ans=0;
		for(int i=1;i<=n;i++)
			if(in[i]==1){
				l[i]=r[i]=a[i],q.push(i),ans+=abs(a[i]);
				l[i]=min(0ll,l[i]),r[i]=max(0ll,r[i]);
				break;
			}
		while(!q.empty()){
			int x=q.front();
			f[x]=1;
			q.pop();
			l[x]-=ll[pre[x]],r[x]+=rr[pre[x]];
//			if(a[x]<=r[x]&&l[x]<=a[x]){
				int L=a[x]-r[x],R=a[x]-l[x],Ll=r[x],Rr=l[x];
				l[x]=max(L,Rr),r[x]=min(R,Ll);
//			}
//			else{
//				ans+=min(abs(l[x]-a[x]),abs(r[x]-a[x]));
//				l[x]=r[x]=a[x];
//				l[x]=min(0ll,l[x]),r[x]=max(0ll,r[x]);
//			}
//			cout<<l[x]<<' '<<r[x]<<' '<<x<<' '<<ans<<'\n';
			for(int i=0;i<v[x].size();i++){
				int y=v[x][i];
				if(!f[y]){
					l[y]+=l[x],r[y]+=r[x];
					rr[x]=max(rr[x],a[y]-r[x]);
					ll[x]=max(ll[x],l[x]-a[y]);
					pre[y]=x;
					q.push(y);
				}
			}
			ans+=ll[x]+rr[x];
		}
		cout<<ans<<'\n';
	}
} 