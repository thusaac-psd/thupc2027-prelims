#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define i1 __int128
#define fr(i,x,n) for(int i=x;i<=n;i++)
#define rf(i,n,x) for(int i=n;i>=x;i--)
#define int ll
const int N=1e6+10,p=1e9+7;
vector<int>e[N],g[N];
int a[N],d[N],ft[N][22];
void dfs(int x,int fa){
	d[x]=d[fa]+1,ft[x][0]=fa;
	for(int y:g[x]){
		if(y!=fa)dfs(y,x);
	}
}
int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	int t=d[x]-d[y];
	for(int i=0;i<=20;i++){
		if(t&(1<<i))x=ft[x][i];
	}
	if(x==y)return x;
	rf(i,20,0){
		if(ft[x][i]!=ft[y][i])x=ft[x][i],y=ft[y][i];
	}
	return ft[x][0];
}
int dis(int x,int y){
	return d[x]+d[y]-d[lca(x,y)]*2;
}
bool ee[2010][2010];
void man(){
	int n,k,x,y;
	cin>>n>>k;
	for(int i=1;i<=n;i++)e[i].clear(),g[i].clear();
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)ee[i][j]=0;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	for(int i=1;i<=n;i++)cin>>a[i];
	dfs(1,0);
	for(int j=1;j<=20;j++){
		fr(i,1,n)ft[i][j]=ft[ft[i][j-1]][j-1];
	}
	unordered_set<int>st;
	fr(i,1,n){
		fr(j,i,n){
			if(abs(a[i]-a[j])==dis(i,j)+k){
				e[i].push_back(j);
				e[j].push_back(i);
//				ee[i][j]=ee[j][i]=1;
				st.insert(i);
				st.insert(j);
//				cerr<<i<<"  "<<j<<"\n";
//				cerr<<i<<"  "<<j<<"\n";
			}
		}
	}
	unordered_map<int,int>mp,ma;
	int cn=0;
	for(int i=1;i<=n;i++){
		if(st.count(i))cn++,mp[i]=cn,ma[cn]=i;
	}
	fr(i,1,n){
		fr(j,i,n){
			if(abs(a[i]-a[j])==dis(i,j)+k){
				e[i].push_back(j);
				ee[mp[i]][mp[j]]=ee[mp[j]][mp[i]]=1;
			}
		}
	}
	int m=st.size();
	ll ans=0;
	if(m>=25)m=25;
//	cout<<m<<"\n";
	fr(s,0,(1<<m)-1){
		vector<int>c; 
		for(int i=1;i<=m;i++){
			if(s&(1<<(i-1)))c.push_back(i);
		}
		bool fl=1;
		for(int i=0;i<c.size();i++){
			for(int j=i+1;j<c.size();j++){
				if(!ee[c[i]][c[j]]){
					fl=0;
					break;
				}
			}
			if(!fl)break;
		}
//		if(fl){
//			for(int i:c)cout<<i<<" ";
//			cout<<"\n";
//		}
		ans+=fl;
	}
//	for(int i=1;i<=n-m;i++)ans=ans*2%p;
	cout<<(ans-1+n-m)%p<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T=1;
	cin>>T;
	while(T--)man();
	return 0;
}