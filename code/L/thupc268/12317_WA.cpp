#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef long long ll;
const int N=2005;
const int mod=1e9+7;
int qpow(int a,int b){
	int ans=1;
	for(;b;b>>=1,a=1ll*a*a%mod)if(b&1)ans=1ll*ans*a%mod;
	return ans;
}
int n,K,a[N],dis[N][N],V,lis[N*2],la[N],lb[N],p2[N];
vector<int>ed[N];
void dfs(int u,int rt,int la){
	for(int v:ed[u])if(v!=la)dis[rt][v]=dis[rt][u]+1,dfs(v,rt,u);
}
int ord[N],dy[N];
bool cmp(int x,int y){return make_pair(a[x],x)<make_pair(a[y],y);}

int stk[N],dep[N],top,iv[N];
vector<int>has[N],has2[N];
vector<pair<int,int> >has3[N];
bool cmpi(int x,int y){return dy[x]<dy[y];}
void get(int u,int la,int rt){
	stk[++top]=u,dep[u]=dep[la]+1;
	if(K<0&&K%2==0&&dep[u]>-K/2&&dy[u]>dy[rt]&&abs(a[u]-a[rt])==dep[u]-1+K){
	//	if(rt==4)cerr<<"push: "<<stk[dep[u]+K/2]<<' '<<u<<'\n';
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
	int ft[N];
	int lowbit(int x){return x&(-x);}
	void add(int p,int v){
		for(;p<=n;p+=lowbit(p))ft[p]=(ft[p]+v)%mod;
	}
	int ask(int p){
		int res=0;
		for(;p;p-=lowbit(p))res=(res+ft[p])%mod;
		return res;
	}
}ft;
int tong[N*2],od[N],fl[N],oa[N];
void Calc(int u,int rt,int fa){
	vector<pair<int,int> >back;
	static int mul[N];
	if(!K){
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)++Ans;
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K){
			Ans=(Ans+p2[ft.ask(dy[u])]-1)%mod;
			ft.add(dy[u],1);
		}
	}
	else{
		if(K%2==0){
			sort(has[u].begin(),has[u].end(),cmpi);		
			for(int p:has[u])mul[la[p]]=1;
			for(int v:ed[u]){
				if(v==fa)continue;
				sort(has2[v].begin(),has2[v].end(),cmpi);
				for(int p:has2[v])++tong[la[p]],fl[la[p]]=0;
				for(int p:has2[v]){
					if(!fl[la[p]]){
						mul[la[p]]=1ll*mul[la[p]]*(tong[la[p]]+1)%mod;
						has3[v].push_back({la[p],tong[la[p]]+1});
					}
					fl[la[p]]=1,--tong[la[p]];
				}
			} 	
			for(int p:has[u])fl[la[p]]=0,oa[la[p]]=ft.ask(la[p]-1),++tong[la[p]];
			int ob=ft.ask(n);
			for(int p:has[u]){
				if(!fl[la[p]]){
					int w=1ll*oa[la[p]]*(mul[la[p]]-tong[la[p]]-1+mod)%mod;
					w=(w+(mul[la[p]]-1+mod)%mod)%mod;
					Ans=(Ans+w)%mod;
					
					w=1ll*ob*(mul[la[p]]-1+mod)%mod;	
					w=(w+(mul[la[p]]-1+mod)%mod)%mod;	
					
					ft.add(la[p],w),back.push_back({la[p],w});
				}
				fl[la[p]]=1,--tong[la[p]];
			}
			if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K){
			//	if(rt==4)cerr<<"ask: "<<u<<' '<<ft.ask(la[u]-1)<<'\n';
				
				Ans=(Ans+ft.ask(la[u]-1))%mod;
			}
		}else if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)++Ans;
	}
	for(int v:ed[u]){
		if(v==fa)continue;
		for(pair<int,int>t:has3[v]){
			int x=t.first,y=t.second;
			ft.add(x,(mod-mul[x]+1)%mod),mul[x]=1ll*mul[x]*iv[y]%mod,ft.add(x,(mul[x]-1+mod)%mod);
		}
		Calc(v,rt,u);
		for(pair<int,int>t:has3[v]){
			int x=t.first,y=t.second;
			ft.add(x,(mod-mul[x]+1)%mod),mul[x]=1ll*mul[x]*y%mod,ft.add(x,(mul[x]-1+mod)%mod);
		}
	}
	if(!K){
		if(dy[u]>dy[rt]&&abs(a[u]-a[rt])==dis[rt][u]+K)ft.add(dy[u],-1);
	}
	else{
		if(K%2==0){
			for(pair<int,int>t:back)ft.add(t.first,(mod-t.second)%mod);
		}
	}
}
signed main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);	
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T;
	cin>>T;
	//int ca=0;
	while(T--){
		cin>>n>>K;
		for(int i=1;i<=n;i++)ed[i].clear();
		for(int i=1,x,y;i<n;i++)cin>>x>>y,ed[x].push_back(y),ed[y].push_back(x);
		p2[0]=1;
		for(int i=1;i<=n;i++)p2[i]=2*p2[i-1]%mod,iv[i]=qpow(i,mod-2);
		V=0;
		for(int i=1;i<=n;i++)cin>>a[i],lis[++V]=a[i],ord[i]=i;
//		++ca;
//		if(ca==62){
//			cerr<<n<<' '<<K<<'\n';
//			for(int i=1;i<=n;i++){
//				for(int v:ed[i])if(i>v)cerr<<i<<' '<<v<<'\n';
//			}
//			for(int i=1;i<=n;i++)cerr<<a[i]<<' ';
//			cerr<<'\n';
//		}		
		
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
				for(int j=1;j<=n;j++)has[j].clear(),has2[j].clear(),has3[j].clear();
				get(s,0,s);
				Calc(s,s,0);
			//	cerr<<"?: "<<s<<' '<<Ans<<'\n';
			}
			cout<<Ans%mod<<'\n';
		}
	} 	
	return 0;
} 