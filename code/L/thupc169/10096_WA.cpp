#include<bits/stdc++.h>

#define ll long long
#define mk make_pair
#define fi first
#define se second

using namespace std;

#define gc getchar
inline int read(){
	int x=0,f=1;char c=getchar();
	for(;(c<'0'||c>'9');c=getchar()){if(c=='-')f=-1;}
	for(;(c>='0'&&c<='9');c=getchar())x=x*10+(c&15);
	return x*f;
}

const int mod=998244353;
int ksm(int x,ll y,int p=mod){
	int ans=1;y%=(p-1);
	for(int i=y;i;i>>=1,x=1ll*x*x%p)if(i&1)ans=1ll*ans*x%p;
	return ans%p;
}
int inv(int x,int p=mod){return ksm(x,p-2,p)%p;}
mt19937 rnd(20071111);
int randint(int l,int r){
	uniform_int_distribution<>dist(l,r);
	return dist(rnd);
}
void add(int &x,int v){x+=v;if(x>=mod)x-=mod;}
void Mod(int &x){if(x>=mod)x-=mod;}
int cmod(int x){if(x>=mod)x-=mod;return x;}

template<typename T>void cmax(T &x,T v){x=max(x,v);}
template<typename T>void cmin(T &x,T v){x=min(x,v);}

const int N=2e3+5;
vector<int>G[N];
int n,a[N],k,D,ans,P[N],Inv[N];
int dis[N][N];

bool chk(int x,int y){return dis[x][y]+k==abs(a[x]-a[y]);}
void work(int rt){
	add(ans,1);
	// cout<<"work rt = "<<rt<<endl;
	vector<int>dep(n+1,0),fak(n+1,0),stk(n+1,0),cnt(n+1,0),del(n+1,0);int top=0;
	function<void(int,int)>calc_dep=[&](int u,int fa){
		stk[++top]=u;
		if(mk(a[u],u)>mk(a[rt],rt)&&chk(u,rt)){
			if(dep[u]>=D)cnt[stk[top-D]]++,fak[u]=stk[top-D];
			if(dep[u]>=D-1&&D-1>=0)del[stk[top-D+1]]++;
			// cout<<" find u = "<<u<<" -> fak = "<<fak[u]<<endl;
		}
		for(int v:G[u])if(v!=fa)dep[v]=dep[u]+1,calc_dep(v,u);
		top--;
	};
	calc_dep(rt,0);

	int now=1;
	function<void(int,int)>dfs=[&](int u,int fa){
		// cout<<" u = "<<u<<" now,cnt = "<<now<<" "<<cnt[u]<<endl;
		int cur=1;
		if(k==0)cur=P[cnt[u]];
		else{
			for(int v:G[u])if(v!=fa)cur=1ll*cur*(del[v]+1)%mod;
		}
		// cout<<" -> cur = "<<cur<<endl;
		add(ans,1ll*now*(cur-1)%mod);
		int mul=1;
		for(int v:G[u])if(v!=fa)mul=1ll*mul*(del[v]+1)%mod;
		int cnow=now;
		for(int v:G[u])if(v!=fa){
			// now+=cnt[u]-del[v];
			if(k==0)now=1ll*cnow*P[cnt[u]]%mod;
			else now=1ll*cnow*mul%mod*Inv[del[v]+1]%mod;
			dfs(v,u);
			now=cnow;
		}
		// now-=cnt[u];
	};
	dfs(rt,0);
	// cout<<" -> ans = "<<ans<<endl;
}

void bfs(int rt){
	queue<int>q;vector<int>d(n+1,-1);
	q.push(rt),d[rt]=0;
	while(q.size()){
		int x=q.front();q.pop();
		for(int y:G[x])if(d[y]==-1)d[y]=d[x]+1,q.push(y);
	}
	for(int i=1;i<=n;i++)dis[rt][i]=d[i];
}

void clr(){
	for(int i=1;i<=n;i++)vector<int>().swap(G[i]);
}

void solve(){
	// n=17,k=-randint(0,3)*2;
	// cout<<n<<" "<<k<<endl;
	n=read(),k=read();
	ans=0;
	for(int i=2;i<=n;i++){
		// int u=randint(1,i-1),v=i;
		// cout<<u<<" "<<v<<endl;
		int u=read(),v=read();
		G[u].emplace_back(v),G[v].emplace_back(u);
	}
	for(int i=1;i<=n;i++)a[i]=read();
	// for(int i=1;i<=n;i++)a[i]=randint(-5,5);
	// for(int i=1;i<=n;i++)cout<<a[i]<<" \n"[i==n];

	for(int i=1;i<=n;i++)bfs(i);

	// int ret=0;
	// auto check=[&](int S){
	// 	for(int i=0;i<n;i++)if(S&(1<<i))for(int j=i+1;j<n;j++)if(S&(1<<j)){
	// 		if(!chk(i+1,j+1))return false;
	// 	}
	// 	return true;
	// };
	// auto tr=[&](int S){
	// 	string res="{";
	// 	for(int i=0;i<n;i++)if(S&(1<<i))res+=to_string(i+1),res+=",";
	// 	res+="}";
	// 	return res;
	// };
	// for(int S=1;S<(1<<n);S++){
	// 	ret+=check(S);
	// 	if(__builtin_popcount(S)>=2&&check(S))cout<<"ok S = "<<tr(S)<<endl;
	// }
	// cout<<"ret = "<<ret<<endl;

	if(k>0||k%2!=0){
		int ans=n;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(chk(i,j))ans++;
		cout<<ans<<'\n';
		return clr();
	}
	D=-k/2;
	// cerr<<"D = "<<D<<endl;

	for(int i=1;i<=n;i++)work(i);
	cout<<ans<<'\n';
	// if(ret!=ans)exit(0);
	clr();
}

signed main(void){

// #ifndef ONLINE_JUDGE
// 	freopen("in.txt","r",stdin);
// #endif

	P[0]=1;for(int i=1;i<=2000;i++)P[i]=cmod(P[i-1]+P[i-1]),Inv[i]=inv(i);
	int tt=read();while(tt--)solve();

	return 0;
}