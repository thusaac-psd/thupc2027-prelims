#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
#define ll long long
ll t,n,a[N],b[N],ans,tt,d[N],x,y;
int head[N],to[N*2],nxt[N*2],cnt,u,v,tp,sum,ord[N],pre[N];
void add(int x,int y){
	to[++cnt]=y;
	nxt[cnt]=head[x];
	head[x]=cnt;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>t;
	while(t--){
		cin>>n;cnt=0;
		for(int i=1;i<=n;i++) head[i]=0,cin>>a[i];
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		tp=sum=0;
		ord[sum++]=1;
		pre[1]=0;
		while(tp<sum){
			u=ord[tp++];
			for(int e=head[u];e;e=nxt[e]){
				if(to[e]==pre[u]) continue;
				pre[to[e]]=u;
				ord[++sum]=to[e];
			}
		}
		ans=0;
		for(int i=sum-1;i>=0;i--){
			u=ord[i];x=abs(a[u]);y=abs(a[u]);
			for(int e=head[u];e;e=nxt[e]){
				if(pre[to[e]]!=u) continue;
				tt=d[to[e]]+abs(a[u]-a[to[e]]);
				if(tt>abs(a[u])) y=x,x=tt;
				else if(tt>y) y=tt;
			}
			d[u]=x;
			ans=max(ans,x+y);
		}
		cout<<ans/2<<'\n';
	}
	return 0;
}