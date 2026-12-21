#include<bits/stdc++.h>
#define int long long
#define MP make_pair
#define GP pair<int,int> 
#define MT make_tuple
#define GT tuple<int,int,int>
#define CKE if(CHECK)
#define FRE if(FIL)
using namespace std;
const int CHECK=0,FIL=0;int read();
const int N=600005;
int n,m,f[N],fr[N],rf[N];GT e[N],b[N];
vector<GP> v[N],g[N];
int find(int i){return f[i]=(f[i]==i)?i:find(f[i]);}
void add(int x,int y,int id){
	v[x].emplace_back(MP(y,id));
	g[y].emplace_back(MP(x,id)); 
}
void dfs(int t){
	f[t]=1;
	for(auto I:v[t]){
		fr[I.second]=1;
		int i=I.first;
		if(!f[i]){
			dfs(i);
		}
	}
}
void dfs2(int t){
	f[t]=1;
	for(auto I:g[t]){
		rf[I.second]=1;
		int i=I.first;
		if(!f[i]){
			dfs2(i);
		}
	}
}
bool cmp(GT i,GT j){
	return get<2>(i)>get<2>(j);
}
signed main(){
	//ios::sync_with_stdio(false);
	//cin.tie(0);cout.tie(0);
	FRE freopen(".in","r",stdin);
	FRE freopen(".out","w",stdout);
	n=read();m=read();
	for(int i=1;i<=m;i++){
		int x=read();int y=read();int w=read();
		e[i]=MT(x,y,w);add(x,y,i);
	}
	int st=read(),ed=n+1;
	int _=read();while(_--){
		int x=read();
		e[++m]=MT(x,ed,N*N);
		add(x,ed,m);
	}
	for(int i=1;i<=n;i++) f[i]=0;
	dfs(st);
	for(int i=1;i<=n;i++) f[i]=0;
	dfs2(ed);
	int ls=0;
	for(int i=1;i<=m;i++){
	//	cout<<get<0>(e[i])<<' '<<get<1>(e[i])<<' '<<get<2>(e[i])<<'\n';
	//	cout<<fr[i]<<' '<<rf[i]<<'\n';
		if(!fr[i] || !rf[i]) continue;
		b[++ls]=e[i];
	}sort(b+1,b+1+ls,cmp);
	int res=0;
	for(int i=1;i<=n+1;i++) f[i]=i;
	for(int i=1;i<=ls;i++){
		int x=get<0>(b[i]),y=get<1>(b[i]),w=get<2>(b[i]);
	//	cout<<x<<' '<<y<<' '<<w<<'\n';
	//	for(int j=1;j<=n+1;j++) cout<<f[j]<<' '; cout<<'\n';
		x=find(x),y=find(y);
		if(x==y) res+=w;
		else f[x]=y;
	}printf("%lld\n",res);
	return 0;
}
int read(){
	int Ca=0;char Cr=' ';int Cf=1;
	while(Cr<'0' || Cr>'9'){Cr=getchar();if(Cr=='-'){Cf=-1;}}
	while(Cr>='0' && Cr<='9'){Ca=Ca*10+Cr-48;Cr=getchar();}
	return Ca*Cf;
}