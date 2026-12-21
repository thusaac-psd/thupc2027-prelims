#include<bits/stdc++.h>
#define ll long long
#define fg cout<<"————————————————————"<<endl
#define mk make_pair
#define pii pair<int,int>
#define pil pair<int,ll>
#define pll pair<ll,ll>
#define inf (ll)1e11
#define mt(x) memset(x,0,sizeof(x))
#define pb push_back
#define ii __int128
#define int long long
//#define int __int128
//#define double long double
#define ull unsigned long long
#define bt bitset<6005>
using namespace std;
const int _=2e6+5,mod=998244353,bas=131313131;
const double eps=1e-10,pi=3.14159265358979323846;
bool M1;
ll ksm(ll x,ll y) {ll res=1,base=x;while(y) {if(y&1) res=res*base%mod;base=base*base%mod,y>>=1;}return res;}
bool ckmax(int &x,int y) {if(x<y){x=y;return 1;}return 0;}
ii read(){ii n=0,k=1;char c='?';while(c>'9'||c<'0'){if(c=='-') k=-1;c=getchar();}while(c>='0'&&c<='9'){n=(n<<1)+(n<<3)+c-'0';c=getchar();}return n*k;}
void write(ii x){if(x<0){putchar('-'),write(-x);}else{if(x>9) write(x/10);putchar(x%10+'0');}}
mt19937 rng(random_device{}());
int n,ans,t1,t2;
int a[_],du[_],lst[_];
vector<int>vt[_];
priority_queue<pii,vector<pii>,greater<pii>>q1;
priority_queue<pii>q2;
void add(int x){
	if(a[x]<0){
		lst[x]=t2;
		q2.push(mk(a[x],x));
	}else if(a[x]>0){
		lst[x]=t1;
		q1.push(mk(a[x],x));
	}else{
		for(auto v:vt[x]){
			du[v]--;
			if(du[v]==1){
				a[v]+=t1+t2;
				add(v);
			}
		}
	}
}
void For_Aiur(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		vt[i].clear();
		lst[i]=0;
		du[i]=0;
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vt[u].pb(v);
		vt[v].pb(u);
		du[u]++;
		du[v]++;
	}
	if(n==1){
		cout<<abs(a[1])<<'\n';
		return;
	}
	ans=0;t1=t2=0;
	for(int i=1;i<=n;i++){
		if(du[i]==1){
//			cout<<"i="<<i<<endl;
			add(i);
		}
	}
	while(!q1.empty()||!q2.empty()){
		while(!q1.empty()){
			pii now=q1.top();q1.pop();
			int u=now.second;a[u]=now.first;
			a[u]+=t1-lst[u];
			ans+=a[u];
			if(a[u]<0) cout<<"AAAAAAAA"<<endl;
			t1-=a[u];
			for(auto v:vt[u]){
				du[v]--;
				if(du[v]==1){
					a[v]+=t1+t2;
					add(v);
				}
			}
		}
		while(!q2.empty()){
			pii now=q2.top();q2.pop();
			int u=now.second;a[u]=now.first;
			a[u]+=t2-lst[u];
			ans-=a[u];
			if(a[u]>0) cout<<"BBBBBBBB"<<endl;
			t2-=a[u];
			for(auto v:vt[u]){
				du[v]--;
				if(du[v]==1){
					a[v]+=t1+t2;
					add(v);
				}
			}
		}
	}
	while(!q1.empty()) q1.pop();
	while(!q2.empty()) q2.pop();
	cout<<ans<<'\n';
	return;
}
bool M2;
signed main(){
//	freopen("foraiur.in","r",stdin);
//	freopen("foraiur.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);srand(time(0));
	int wlae=1,cloc=clock();
	cin>>wlae;
//	pw[0]=1;for(int i=1;i<_;i++) pw[i]=pw[i-1]*bas%mod;
//	fac[0]=1;for(int i=1;i<_;i++) fac[i]=1ll*fac[i-1]*i%mod;inv[_-1]=ksm(fac[_-1],mod-2);for(int i=_-1;i>=1;i--) inv[i-1]=1ll*inv[i]*i%mod;
	while(wlae--) For_Aiur();
	cerr<<endl<<"————————————————————————————"<<endl;
	cerr<<"used time:"<<(double)((double)(clock()-cloc)/1000.0)<<"s"<<endl;
	cerr<<"used memoty:"<<(&M2-&M1)/1024/1024<<"MB"<<endl;
	return 0;
}
/*
2
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4

*/