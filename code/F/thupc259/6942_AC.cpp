#include<bits/stdc++.h>
#include<cassert>
#define maxn 550100
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define int long long
inline ll sqr(ll x){return x*x;}
inline ll min(ll x,ll y){return x+=(y<x)*(y-x);}
inline ll max(ll x,ll y){return x+=(x<y)*(y-x);}
inline ll min(ll x,ll y,ll z){return min(min(x,y),z);}
inline ll max(ll x,ll y,ll z){return max(max(x,y),z);}
using namespace std;
mt19937_64 yrand((std::chrono::high_resolution_clock::now()).time_since_epoch().count());
const int Mod=998244353,N=2e5,inf=(int)1e18+7,Inv=(Mod+1)/2,Blen=1000,V=1e9;
inline int reduce(int x){return x-(x>=Mod)*Mod;}
inline int reduce(int x,int Mod){return x-(x>=Mod)*Mod;}

int n,a[maxn],id[maxn];
pair<int,int>p[maxn];
vector<int>e[maxn];
vector<pair<int,int> >t[maxn];
vector<vector<int> >ans;
void dfs(int x){
	if(e[x].empty()){
		assert(id[x]);
		return;
	}
	vector<int>vec;
	for(int i:e[x]){
		dfs(i);
		vec.emplace_back(id[i]);
	}
	sort(vec.begin(),vec.end());
	ans.emplace_back(vec);
	id[x]=vec[0];
}
inline void solve(int){
	ans.clear();
	for(int i=0;i<=60;i++) t[i].clear();
	for(int i=1;i<=n+n;i++) e[i].clear();
	cin>>n;
	int sum=0;
	for(int i=1;i<=n;i++){
		cin>>a[i],sum+=a[i];
	}
	int A=0,B=0;
	while(sum%2==0) sum/=2,A++;
	while(sum%3==0) sum/=3,B++;
	for(int i=1;i<=n;i++){
		if(a[i]%sum) return cout<<"No\n",void();
		int x=a[i]/sum;
		p[i]=make_pair(0,0);
		while(x%3==0) x/=3,p[i].fi++;
		while(x%2==0) x/=2,p[i].se++;
		if(x!=1) return cout<<"No\n",void();
		t[p[i].fi].emplace_back(p[i].se,i);
		// cerr<<p[i].fi<<' '<<p[i].se<<';';
	}
	// cerr<<'\n';
	// cerr<<B<<' '<<A<<'\n';
	int cnt=0;
	set<pair<int,int> >cur;
	cur.emplace(A,++cnt);
	for(int i=B;i>=0;i--){
		sort(t[i].begin(),t[i].end());
		for(auto j:t[i]){
			auto it=cur.lower_bound(make_pair(j.fi,0));
			if(it==cur.end()) return cout<<"No\n",void();
			auto tmp=*it;cur.erase(it);
			while(tmp.fi!=j.fi){
				// cerr<<tmp.se<<' '<<cnt+1<<' '<<cnt+2<<'\n';
				tmp.fi--;
				e[tmp.se].emplace_back(cnt+1),e[tmp.se].emplace_back(cnt+2);
				cnt++;
				cur.emplace(tmp.fi,cnt);
				cnt++;
				tmp=make_pair(tmp.fi,cnt);
				if(cnt>n+n) return cout<<"No\n",void();
			}
			id[tmp.se]=j.se;
		}
		if(cnt+cur.size()*3>n+n) return cout<<"No\n",void();
		set<pair<int,int> >nxt;
		for(auto i:cur){
			// cerr<<i.se<<' '<<cnt+1<<' '<<cnt+2<<' '<<cnt+3<<'\n';
			e[i.se].emplace_back(cnt+1),e[i.se].emplace_back(cnt+2),e[i.se].emplace_back(cnt+3);
			nxt.emplace(i.fi,cnt+1),nxt.emplace(i.fi,cnt+2),nxt.emplace(i.fi,cnt+3);
			cnt+=3;
		}
		swap(cur,nxt);
	}
	assert(cur.empty());
	cout<<"Yes\n";
	dfs(1);
	cout<<ans.size()<<'\n';
	for(auto i:ans){
		cout<<i.size()<<' ';
		for(auto j:i) cout<<j<<' ';
		cout<<'\n';
	}
}
signed main(){
	// #define FILE "test"
	#ifdef LOCAL
	assert(freopen("test.in","r",stdin));
	assert(freopen("test.out","w",stdout));
	#elif !defined(ONLINE_JUDGE)&&defined(FILE)
	assert(freopen(FILE".in","r",stdin));
	assert(freopen(FILE".out","w",stdout));
	#endif
	ios::sync_with_stdio(0),cin.tie(0);
	// init();
	signed T=1;
	cin>>T;
	for(int Tid=0;Tid<T;Tid++) solve(Tid);
	cerr<<"Time: "<<clock()*1000/CLOCKS_PER_SEC<<" ms\n";
	return 0;
}