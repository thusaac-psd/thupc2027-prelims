#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define Cl(x)memset(x,0,sizeof(x))
#define all(x)x.begin(),x.end()
const int DC=1;
const ll mod=1e9+7;
const int N=500005;
ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}
ll qpow(ll a,ll b){ll s=1;for(;b;b>>=1,a=a*a%mod)if(b&1)s=s*a%mod;return s;}
mt19937 rng(114514);
int rd(int l,int r){return rng()%(r-l+1)+l;}

int n,k;
vector<int>v[2000005];
ll a[2000005];
ll su[2000005],sd[2000005];
ll ans;
void dfs(int now,int fa){
	su[now]=max(0ll,0-a[now]);
	sd[now]=max(0ll,a[now]-0);
	ans=max({ans,su[now],sd[now]});
	for(auto i:v[now])if(i^fa){
		dfs(i,now);
		ans=max(ans,su[now]+max(0ll,a[now]-a[i])+sd[i]);
		ans=max(ans,su[i]+max(0ll,a[i]-a[now])+sd[now]);
		su[now]=max(su[now],su[i]+max(0ll,a[i]-a[now]));
		sd[now]=max(sd[now],sd[i]+max(0ll,a[now]-a[i]));
	}
}

void INIT(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void SOLVE(int ct){
	cin>>n;
	for(int i=1;i<=n;i++)su[i]=sd[i]=0,v[i].clear();
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1,x,y;i<n;i++)cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
	ans=0;
	dfs(1,1);
	cout<<ans<<"\n";
}
int main(){
	// freopen("tmp.in","r",stdin);
	// freopen("tmp.out","w",stdout);
	INIT();
	int T;DC?cin>>T,1:T=1;
	for(int _c=1;_c<=T;_c++)SOLVE(_c);
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}

