/*
    Author: YZB
    Problem:
    Status:
*/
#include <bits/stdc++.h>
#define int long long
//#define FILE
using namespace std;
int n,m;
const int N=3e5+5;
int ft[N],rt[N],v1[N],v2[N];
vector<pair<int,int>> vc[N],G[N];
int ff(int x){
	return rt[x]==x?x:rt[x]=ff(rt[x]);
}
int ce;
array<int,3> E[N];
signed main(){
#ifdef FILE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
    	int x,y,z;
    	cin>>x>>y>>z;
    	vc[x].push_back({y,z});
    	G[y].push_back({x,z});
	}
	int s,ct,tt;
	cin>>s>>ct;
	for(int i=1;i<=ct;i++){
		int x;
		cin>>x;
		ft[x]=1;
		tt=x;
	}
	queue<int> Q;
	Q.push(s),v1[s]=1;
	while(!Q.empty()){
		int x=Q.front(); Q.pop();
		for(auto [y,w]:vc[x])if(!v1[y])v1[y]=1,Q.push(y);
	}
	for(int i=1;i<=n;i++)if(ft[i])Q.push(i),v2[i]=1;
	while(!Q.empty()){
		int x=Q.front(); Q.pop();
		for(auto [y,w]:G[x])if(!v2[y])v2[y]=1,Q.push(y);
	}
	for(int i=1;i<=n;i++)for(auto [x,w]:vc[i])if(v1[i]&&v2[x]){
		E[++ce]={w,i,x};
	}
	sort(E+1,E+ce+1);
	for(int i=1;i<=n;i++){
		if(ft[i])rt[i]=tt;
		else rt[i]=i;
	}
	int ans=0;
	for(int i=ce;i;i--){
		int x=ff(E[i][1]),y=ff(E[i][2]);
		if(x!=y)rt[y]=x;
		else ans+=E[i][0];
	}
	cout<<ans<<'\n';
    return 0;
}
/*
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
*/
