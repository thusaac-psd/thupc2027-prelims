#include<bits/stdc++.h>
#define B7 __int128
#define pb push_back
#define point pair<int,int>
#define U6 unsigned long long
#define x first
#define y second
#define Qin ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define mpr make_pair
using namespace std;void solve();void init();
void file(string s){freopen((s+".in").c_str(),"r",stdin);freopen((s+".out").c_str(),"w",stdout);}
int main(){Qin;init();int t,M=0;M?(cin>>t,0):t=1;while(t--)solve();return 0;}
#define int long long
const int inf=1e18,N_=100050,mod=998244353,P=1e9+7,N=1e6+50,N2=5050;
void init(){}
int fa[N];
int find(int x){
	if(fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
struct edge{
	int u,v,w;
}E[N];
bool cmp(edge a,edge b){
	return a.w>b.w;
}
void solve(){
	int n,m,s,l;
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>E[i].u>>E[i].v>>E[i].w;
	}
	cin>>s>>l;
	for(int i=1;i<=l;i++){
		int x;
		cin>>x;
		E[++m]={x,n+1,0x3f3f3f3f};
	}
	n++;
	for(int i=1;i<=n;i++)fa[i]=i;
	sort(E+1,E+1+m,cmp);
	int sum=0,ans=0;
	for(int i=1;i<=m;i++)sum+=E[i].w;
	for(int i=1;i<=m;i++){
		int u=E[i].u,v=E[i].v;
		int w=E[i].w;
		int U=find(u),V=find(v);
		if(U==V){
			continue;
		}
		fa[U]=V;
		ans+=w;
	}
	cout<<sum-ans;
};