#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e6+10;
int T,n,a[maxn],x,y,val1[maxn],val2[maxn],ans,st[maxn<<1],tp;
//val1为-1,val2为+1 
vector<int>tu[maxn];
inline void dfs(int q,int w){
	val1[q]=0;
	val2[q]=0;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		dfs(tu[q][i],q);
	}
	if(a[q]>0){
		val1[q]=max(val1[q],a[q]);
	}
	else{
		val2[q]=max(val2[q],-a[q]);
	}
	tp=0;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		st[++tp]=max(0ll,val1[tu[q][i]]-val1[q]);
		st[++tp]=max(0ll,val2[tu[q][i]]-val2[q]);
	}
	if(tp){
		sort(st+1,st+1+tp);
		val1[q]+=st[tp-1];
		val2[q]+=st[tp-1];
		ans+=st[tp]-st[tp-1];
	}
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			vector<int>().swap(tu[i]);
		}
		for(int i=1;i<n;i++){
			cin>>x>>y;
			tu[x].push_back(y);
			tu[y].push_back(x);
		}
		ans=0;
		dfs(1,0);
		ans+=val1[1];
		ans+=val2[1];
		cout<<ans<<'\n';
	}
	return 0;
}