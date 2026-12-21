#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2005;
const int mod=1e9+7;
int n,K,a[N],dis[N][N],V,lis[N*2],la[N],lb[N],p2[N];
vector<int>ed[N];
void dfs(int u,int rt,int la){
	for(int v:ed[u])if(v!=la)dis[rt][v]=dis[rt][u]+1,dfs(v,rt,u);
}
int ord[N],dy[N];
bool cmp(int x,int y){return make_pair(a[x],x)<make_pair(a[y],y);}

int stk[N],dep[N],top;
vector<int>has[N],has2[N];
bool cmpi(int x,int y){return dy[x]<dy[y];}
void get(int u,int la,int rt){
	stk[++top]=u,dep[u]=dep[la]+1;
	if(K<0&&K%2==0&&dep[u]>-K/2&&dy[u]>dy[rt]&&abs(a[u]-a[rt])==dep[u]-1+K){
	//	if(rt==2)cerr<<"push: "<<stk[dep[u]+K/2]<<' '<<u<<'\n';
		has[stk[dep[u]+K/2]].push_back(u);	
		has2[stk[dep[u]+K/2+1]].push_back(u);	
	}
	for(int v:ed[u]){
		if(v==la)continue;
		get(v,u,rt);
	}
	--top;
}
ll Ans=0;
struct fenwick{
	ll ft[N];
	int lowbit(int x){return x&(-x);}
	void add(int p,int v){
		for(;p<=n;p+=lowbit(p))ft[p]+=v;
	}
	ll ask(int p){
		ll res=0;
		for(;p;p-=lowbit(p))res+=ft[p];
		return res;
	}
}ft;
int tong[N*2],od[N];
void Calc(int u,int rt,int fa){
	if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)++Ans;
	if(!K){
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K){
			Ans=(Ans+p2[ft.ask(dy[u])]-1)%mod;
			ft.add(dy[u],1);
		}
	}
	else{
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)Ans+=ft.ask(dy[u]);
		if(K%2==0){
			sort(has[u].begin(),has[u].end(),cmpi);
			for(int p:has[u])od[p]=tong[la[p]]+1,ft.add(dy[p],od[p]),++tong[la[p]];
			for(int p:has[u])--tong[la[p]];
			for(int v:ed[u]){
				if(v==fa)continue;
				sort(has2[v].begin(),has2[v].end(),cmpi);
				for(int p:has2[v])od[p]-=tong[la[p]],ft.add(dy[p],-tong[la[p]]),++tong[la[p]];
				for(int p:has2[v])--tong[la[p]];
			} 	
		}
	}
	for(int v:ed[u]){
		if(v==fa)continue;
		for(int p:has2[v])ft.add(dy[p],-od[p]);
		Calc(v,rt,u);		
		for(int p:has2[v])ft.add(dy[p],od[p]);	
	}
	if(!K){
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)ft.add(dy[u],-1);
	}
	else{
		if(K%2==0){
			for(int p:has[u])ft.add(dy[p],-od[p]);
		}
	}
}


int main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);	
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	//感觉不管怎样，方案都不会超过4个点 
	int T;
	cin>>T;
	while(T--){
		cin>>n>>K;
		for(int i=1;i<=n;i++)ed[i].clear();
		for(int i=1,x,y;i<n;i++)cin>>x>>y,ed[x].push_back(y),ed[y].push_back(x);
		p2[0]=1;
		for(int i=1;i<=n;i++)p2[i]=2*p2[i-1]%mod;
		
		for(int i=1;i<=n;i++)cin>>a[i],lis[++V]=a[i],ord[i]=i;
		sort(ord+1,ord+1+n,cmp);
		for(int i=1;i<=n;i++)dy[ord[i]]=i;
		
		sort(lis+1,lis+1+V);
		V=unique(lis+1,lis+1+V)-lis-1;
		for(int i=1;i<=n;i++){
			la[i]=lower_bound(lis+1,lis+1+V,a[i])-lis;	
		}
		for(int i=1;i<=n;i++){
			dis[i][i]=0;
			dfs(i,i,0);
		}
		if(K>0){
			int ans=n;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)ans+=abs(a[i]-a[j])==dis[i][j]+K;
			cout<<ans<<'\n';
		}else{
			Ans=n;
			for(int s=1;s<=n;s++){
				for(int j=1;j<=n;j++)has[j].clear(),has2[j].clear();
				get(s,0,s);
				Calc(s,s,0);
			//	cerr<<"?: "<<s<<' '<<Ans<<'\n';
			}
			cout<<Ans%mod<<'\n';
		}
	} 	
	return 0;
} 