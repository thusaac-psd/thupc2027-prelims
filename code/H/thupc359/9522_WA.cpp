#include<bits/stdc++.h>
#define ll long long
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int> 
#define pb push_back
#define mk make_pair 
#define fi first
#define se second 
using namespace std;
const int N = 2e6+2;
int n,m,hd;
int p[N],fa[N];
ll a[N],f[N],g[N];
vector<int> v[N];
void solve(){
	cin>>n;m = 0;hd = 1;
	fr(i,1,n)cin>>a[i],v[i].clear(),f[i] = g[i] = 0;
	fr(i,2,n){int s1,s2;cin>>s1>>s2;v[s1].pb(s2);v[s2].pb(s1);}
	p[++m] = 1;fa[1] = 0;
	while(hd<=m){
		int u = p[hd++];
		for(auto x:v[u])if(x!=fa[u])fa[x] = u,p[++m] = x;
	}
	rf(i,n,1){
		int u = p[i];ll add = 0,sub = 0;
		for(auto x:v[u])if(x!=fa[u])add = max(add,f[x]),sub = max(sub,g[x]);
		if(a[u]==0)f[u] = add,g[u] = sub;
		else if(a[u]>0)f[u] = add,g[u] = sub+a[u];
		else f[u] = add-a[u],g[u] = sub;
	}
	if(a[1]==0&&f[1]==0&&g[1]>0)f[1] = g[1];
	if(a[1]==0&&f[1]>0&&g[1]==0)g[1] = f[1];
	cout<<f[1]+g[1]<<"\n";
}
int main(){
	ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0); 
	int T;cin>>T;
	while(T--)solve();
	return 0;
}
