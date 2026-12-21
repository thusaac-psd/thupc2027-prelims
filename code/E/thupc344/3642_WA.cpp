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
const int _=2e5+5,mod=998244353,bas=131313131;
const double eps=1e-10,pi=3.14159265358979323846;
bool M1;
ll ksm(ll x,ll y) {ll res=1,base=x;while(y) {if(y&1) res=res*base%mod;base=base*base%mod,y>>=1;}return res;}
bool ckmax(int &x,int y) {if(x<y){x=y;return 1;}return 0;}
ii read(){ii n=0,k=1;char c='?';while(c>'9'||c<'0'){if(c=='-') k=-1;c=getchar();}while(c>='0'&&c<='9'){n=(n<<1)+(n<<3)+c-'0';c=getchar();}return n*k;}
void write(ii x){if(x<0){putchar('-'),write(-x);}else{if(x>9) write(x/10);putchar(x%10+'0');}}
mt19937 rng(random_device{}());
int n,m,rt,pos;
pii vt[_];
vector<int>wt[_];
void For_Aiur(){
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		vt[i].first=i,vt[i].second=i+n/2;
		if(vt[i].second<vt[i].first) vt[i].second=vt[i].first;
		cout<<vt[i].first<<" "<<vt[i].second<<endl;
		wt[vt[i].first].pb((i+i/100+i%10)*bas);
		wt[vt[i].second+1].pb(-(i+i/100+i%10)*bas);
	}
	string s;
	cin>>s;
	s=" "+s;
	for(int i=1;i<=m;i++){
		if(s[i]=='1'){
			rt+=(i+i/100+i%10)*bas;
		}
	}
	for(int i=1,res=0;i<=n;i++){
		for(auto v:wt[i]){
			res+=v;
		}
		if(res==rt&&pos) cout<<"???"<<endl;
		if(res==rt) pos=i;
	}
	cout<<pos<<endl;
	return;
}
bool M2;
signed main() {
//	freopen("foraiur.in","r",stdin);
//	freopen("foraiur.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);srand(time(0));
	int wlae=1,cloc=clock();
//	cin>>wlae;
//	pw[0]=1;for(int i=1;i<_;i++) pw[i]=pw[i-1]*bas%mod;
//	fac[0]=1;for(int i=1;i<_;i++) fac[i]=1ll*fac[i-1]*i%mod;inv[_-1]=ksm(fac[_-1],mod-2);for(int i=_-1;i>=1;i--) inv[i-1]=1ll*inv[i]*i%mod;
	while(wlae--) For_Aiur();
	cerr<<endl<<"————————————————————————————"<<endl;
	cerr<<"used time:"<<(double)((double)(clock()-cloc)/1000.0)<<"s"<<endl;
	cerr<<"used memoty:"<<(&M2-&M1)/1024/1024<<"MB"<<endl;
	return 0;
}
/*

*/