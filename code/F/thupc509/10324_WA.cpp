bool M1;
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define uint unsigned int
#define ll long long
#define ull unsigned long long
#define LL __int128
#define db double
#define LD long double
#define Pii pair<int,int>
#define Pll pair<ll,ll>
#define Pull pair<ull,ull>
#define Pdb pair<db,db>
#define fir first
#define sec second
#define vec vector<int>
#define pb push_back
#define qlr cerr<<"qlr\n"
#define dyh cerr<<"dyh\n"
#define pc(x) __builtin_popcount(x)
#define uni(x,y) uniform_int_distribution<int>(x,y)(rng)
#define unl(x,y) uniform_int_distribution<ll>(x,y)(rng)
#define unr(x,y) uniform_real_distribution<LD>(x,y)(rng)
#define F(i,a,b) for(int i=a,i##end=b;i<=i##end;i++)
#define UF(i,a,b) for(int i=a,i##end=b;i>=i##end;i--)
#define look_memory cerr<<'\n'<<abs(&M1-&M2)/1024.0/1024<<'\n'
#define look_time cerr<<'\n'<<clock()*1.0/CLOCKS_PER_SEC<<'\n'
int _T;
int n,tot;
ll sum;
ll a[200010];
vec ans[1000010];
map<ll,vec> mp;
void solve(){
	cin>>n;
	vector<ll> a(n);
	ll S=0;
	for(auto &x:a){
		cin>>x;
		S+=x;
	}
	int A=0,B=0;
	{
		ll t=S;
		while(t%2==0) t/=2,A++;
		while(t%3==0) t/=3,B++;
	}
	vector<vector<int>> init(A+1,vector<int>(B+1,0));
	bool ok=true;
	for(ll v:a){
		if(v<=0||S%v!=0){
			ok=false;
			break;
		}
		ll w=S/v;
		int x=0,y=0;
		while(w%2==0) w/=2,x++;
		while(w%3==0) w/=3,y++;
		if(w!=1||x>A||y>B){
			ok=false;
			break;
		}
		init[x][y]++;
	}
	if(!ok){
		cout<<"No\n";
		return;
	}
	vector<vector<ll>> X(A+1,vector<ll>(B+1,0)),Y(A+1,vector<ll>(B+1,0));
	vector<ll> D(B+1,0);
	bool feasible=true;
	for(int x=A;x>=1&&feasible;x--){
		vector<ll> V(B+2,0),P(B+2,0);
		for(int y=B;y>=0;y--){
			ll s=D[y]+init[x][y];
			V[y]=(V[y+1]+s)/3;
			P[y]=P[y+1]^(s&1LL);
			if(V[y]<P[y]){feasible=false;break;}
		}
		if(!feasible||P[0]!=0){feasible=false;return;}
		vector<ll> z(B+2,0),Xrow(B+1,0);
		for(int y=0;y<=B;y++){
			ll s=D[y]+init[x][y];
			ll lo=3*z[y]-s;
			if(lo<0) lo=0;
			ll cand=lo;
			if((cand&1LL)!=P[y+1]) ++cand;
			if(cand>V[y+1]){
				feasible=false;
				break;
			}
			z[y+1]=cand;
			ll num=cand+s-3*z[y];
			if(num<0||(num&1LL)){
				feasible=false;
				break;
			}
			Xrow[y]=num/2;
		}
		if(!feasible) break;
		X[x]=Xrow;
		for(int y=0;y<=B;y++) Y[x][y]=z[y];
		D=Xrow;
	}
	if(feasible){
		vector<ll> X1(B+1,0);
		if(A>=1) X1=X[1];
		ll y=1-init[0][0]-X1[0];
		if(y<0) feasible=false;
		else{
			vector<ll> Y0(B+2,0);
			Y0[1]=y;
			for(int b=1;b<=B;b++){
				y=3*y-init[0][b]-X1[b];
				if(y<0){feasible=false;break;}
				Y0[b+1]=y;
			}
			if(feasible&&y!=0) feasible=false;
			if(feasible)
				for(int b=0;b<=B;b++) Y[0][b]=Y0[b];
		}
	}
	if(!feasible){
		cout<<"No\n";
		return;
	}
	unordered_map<ll,vector<int>> lst;
	lst.reserve((size_t)n*2+10);
	for(int i=0;i<n;i++) lst[a[i]].pb(i+1);
	vector<pair<int,array<int,3>>> ops;
	ops.reserve(n>0?n-1:0);
	vector<ll> pow2(A+1,1),pow3(B+1,1);
	for(int i=1;i<=A;i++) pow2[i]=pow2[i-1]*2;
	for(int i=1;i<=B;i++) pow3[i]=pow3[i-1]*3;
	for(int x=A;x>=0&&ok;x--){
		for(int y=B;y>=0;y--){
			if(x==0&&y==0) continue;
			ll w=pow2[x]*pow3[y];
			ll v=S/w;
			auto it=lst.find(v);
			if(it==lst.end()){
				if(X[x][y]!=0||Y[x][y]!=0) ok=false;
				continue;
			}
			vector<int> &L=it->sec;
			ll need=2*X[x][y]+3*Y[x][y];
			if((ll)L.size()!=need){
				ok=false;
				break;
			}
			size_t ptr=0;
			for(ll k=0;k<X[x][y];k++){
				int i1=L[ptr++],i2=L[ptr++];
				int ni=min(i1,i2);
				ops.pb({2,{i1,i2,0}});
				lst[v*2].pb(ni);
			}
			for(ll k=0;k<Y[x][y];k++){
				int i1=L[ptr++],i2=L[ptr++],i3=L[ptr++];
				int ni=min(i1,min(i2,i3));
				ops.pb({3,{i1,i2,i3}});
				lst[v*3].pb(ni);
			}
			if(ptr!=L.size()){
				ok=false;
				break;
			}
		}
	}
	if(!ok){
		cout<<"No\n";
		return;
	}
	auto rit=lst.find(S);
	if(rit==lst.end()||rit->sec.size()!=1){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	cout<<ops.size()<<'\n';
	for(auto &op:ops){
		cout<<op.fir;
		for(int k=0;k<op.fir;k++) cout<<' '<<op.sec[k];
		cout<<'\n';
	}
}
bool M2;
int main(){
	srand(time(0)^(*new int));
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>_T;
	while(_T--) solve();
	look_memory;
	look_time;
	return 0;
}