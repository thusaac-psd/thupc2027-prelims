#include<bits/stdc++.h>
#define N 2000005
#define pa pair<int,int>
#define ll long long
#define fi first
#define se second
#define u128 __int128
using namespace std;
vector<int>v[N];
ll a[N],f[N][2];
int n;
struct node{
	ll mx[2];
	void add(ll x){
		if(x>mx[0])mx[1]=mx[0],mx[0]=x;
		else if(x>mx[1])mx[1]=x;
	}
}em;
ll ge1(ll x){return x<0?-x:0;}
ll ge2(ll x){return x>0?x:0;}
ll ans=0;
void dfs(int x,int y){
	node p=em;
	for(auto vv:v[x])if(vv!=y){
		dfs(vv,x);
		p.add(f[vv][0]);
		p.add(f[vv][1]);
	}ll u=ge1(a[x])-ge1(a[y]),v=ge2(a[x])-ge2(a[y]);
	f[x][0]=max(u,v)+p.mx[0];f[x][1]=min(u,v)+p.mx[1];
	ans=abs(a[x])+p.mx[0]+p.mx[1];
}void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];v[i].clear();
	}for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		v[a].push_back(b);
		v[b].push_back(a);
	}dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	cin>>t;
	while(t--)solve();
	return 0;
}