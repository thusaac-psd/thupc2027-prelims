#include<bits/stdc++.h>
using namespace std;
#define long long long
vector<int>e[2000010];
int n,T;long w[2000010],v[2000010],res;
long f1[2000010],f2[2000010],s[2000010];
void dfs(int p,int f){
	f1[p]=f2[p]=0;long a=0,b=0;
	for(int q:e[p])if(q!=f){
		dfs(q,p),f1[p]=max(f1[p],f1[q]);
		if(f2[q]>a)b=a,a=f2[q];
		else b=max(b,f2[q]);
	}
	v[p]-=f1[p];
	if(v[p]<0)f2[p]=max(b,-v[p]);
	else f1[p]+=v[p]+b,f2[p]=b;
	s[p]=f2[p];
	for(int q:e[p])if(q!=f)
		s[p]+=s[q]-min(f2[p],f2[q]);
}
void slv(){
	cin>>n,res=1e18;
	for(int i=1;i<=n;i++)cin>>w[i],e[i].clear();
	for(int i=1,a,b;i<n;i++)cin>>a>>b,e[a].push_back(b),e[b].push_back(a);
	for(int i=1;i<=n;i++){
		for(int j=0;j<=n;j++)v[j]=w[j],s[j]=0;
		dfs(i,0),res=min(res,f1[i]+s[i]);
	}
	cout<<res<<"\n";
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    for(cin>>T;T--;)slv();
    return 0;
}