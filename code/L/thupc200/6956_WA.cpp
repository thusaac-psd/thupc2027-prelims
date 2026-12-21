#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pii;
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
vector<int>v[2005];
ll a[2005];
int dep[2005];
ll ed[2005],al[2005];
ll ans;
void dfs(int now,int fa,int hi,int lo){
	dep[now]=dep[fa]+1;
	if(now!=fa){
		if(a[now]==a[hi]+(dep[now]-dep[hi]))
			ed[now]=al[hi],al[now]=al[hi]*2%mod,hi=now;
		if(a[now]==a[lo]-(dep[now]-dep[lo]))
			ed[now]=al[lo],al[now]=al[lo]*2%mod,lo=now;
	}
	// cerr<<now<<": "<<ed[now]<<" "<<al[now]<<" "<<hi<<" "<<lo<<"\n";
	(ans+=ed[now])%=mod;
	for(auto i:v[now])if(i^fa)dfs(i,now,hi,lo);
}
struct nd{
	ll s1,s2,s3,s;
	nd(){s1=s2=s3=0;s=1;}
	void add(ll v){
		(s3+=s2*v)%=mod;
		(s2+=s1*v)%=mod;
		(s1+=v)%=mod;
		s=s*(v+1)%mod;
	}
	ll q(){return (s+mod-s1+mod-s2+mod-s3-1)%mod;}
};
map<ll,nd>mp;
map<ll,int>buc;
void dfs0(int now,int fa){
	dep[now]=dep[fa]+1;
	if(dep[now]*2==-k)buc[a[now]]++;
	for(auto i:v[now])if(i^fa)dfs0(i,now);
}
bitset<2005>wtf[2005];

void INIT(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void SOLVE(int ct){
	cin>>n>>k;
	ans=0;
	for(int i=1;i<=n;i++)v[i].clear();
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	for(int i=1;i<=n;i++)cin>>a[i],wtf[i].reset();
	// if(ct==70){
	// 	cerr<<n<<" "<<k<<"\n";
	// 	for(int i=1;i<=n;i++)cerr<<a[i]<<" ";
	// 	cerr<<"\n";
	// }
	if(k==0){
		for(int c=1;c<=n;c++){
			for(int i=1;i<=n;i++)ed[i]=al[i]=0;
			al[c]=1;
			dep[c]=-1;
			// cerr<<c<<"::::::::\n";
			dfs(c,c,c,c);
		}
		cout<<(ans*(mod+1>>1)+n)%mod<<"\n";
		return;
	}
	ans=n;
	for(int i=1;i<=n;i++){
		dep[i]=-1;
		dfs0(i,i);
		for(int j=1;j<i;j++)if(dep[j]+k==abs(a[i]-a[j])){
			ans++;
			wtf[i][j]=wtf[j][i]=1;
			// cerr<<i<<","<<j<<"\n";
		}
	}
	ll qnq=0;
	for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(wtf[i][j]){
		qnq+=(wtf[i]&wtf[j]).count();
	}
	// cerr<<qnq<<" "<<ans<<"\n";
	(ans+=qnq/3)%=mod;
	for(int c=1;c<=n;c++){
		// cerr<<c<<":\n";
		mp.clear();
		dep[c]=0;
		for(auto i:v[c]){
			buc.clear();
			dfs0(i,c);
			for(auto[va,occ]:buc)mp[va].add(occ);
		}
		for(auto[va,tmp]:mp)(ans+=tmp.q())%=mod;
	}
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

