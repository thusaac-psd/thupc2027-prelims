#include<bits/stdc++.h>
#define int long long
#define N 200005
#define mod 1000000007
#define B 13331
#define pii pair<int,int>
#define x first
#define y second
#define pct __builtin_popcount
#define mpi make_pair
#define inf 1e9
#define eps 1e-10
using namespace std;
int Tc=1;
pii a[N];
struct node{
	pii p,q,r;
	bool operator<(const node &t)const{
		if(p!=t.p)return p<t.p;
		if(q!=t.q)return q<t.q;
		return r<t.r;
	}
};
map<node,bool>mp;
void dfs(node x){
	if(mp.count(x))return;
	mp[x]=1;
	auto p=x.p,q=x.q,r=x.r;
	node y={{-q.x,-q.y},{-p.x,-p.y},r};
	dfs(y);
	y={r,q,p};
	dfs(y);
	y={p,{-r.x,-r.y},{-q.x,-q.y}};
	dfs(y);
}
int crs(pii x,pii y){
	return x.x*y.y-x.y*y.x;
}
int gcd(int a,int b){
	return b?gcd(b,a%b):a;
}
void solve(int cs){
	if(!cs)return;
	int sx,sy;
	for(int i=1;i<=3;i++){
		cin>>a[i].x>>a[i].y;
		sx=a[1].x;sy=a[1].y;
	}
	pii p={a[2].x-a[1].x,a[2].y-a[1].y};
	pii q={a[3].x-a[1].x,a[3].y-a[1].y};
	pii r={a[3].x-a[2].x,a[3].y-a[2].y};
	mp.clear();
	node x={p,q,r};
	dfs(x);
	int tx,ty;
	for(int i=1;i<=3;i++){
		cin>>a[i].x>>a[i].y;
		tx=a[1].x;ty=a[1].y;
	}
	pii pp={a[2].x-a[1].x,a[2].y-a[1].y};
	pii qq={a[3].x-a[1].x,a[3].y-a[1].y};
	pii rr={a[3].x-a[2].x,a[3].y-a[2].y};
	if(mp.count({pp,qq,rr})){
		pii ao={tx-sx,ty-sy};
		pii ap={q.x*2-p.x,q.y*2-p.y};
		pii bp={p.x*2-q.x,p.y*2-q.y};
		int d=crs(ap,bp);
		if(d){
			int ac=crs(ao,bp),bc=crs(ap,ao);
			if(ac%d||bc%d){
				cout<<"No\n";
				return;
			}
			cout<<"Yes\n";
		}
		else{
			if(ap.x==0&&bp.x==0&&ap.y==0&&bp.y==0){
				if(ao.x!=0||ao.y!=0)cout<<"No\n";
				else cout<<"Yes\n";
				return;
			}
			if(ap.x||bp.x){
				int g=gcd(abs(ap.x),abs(bp.x));
				if(ao.x%g)cout<<"No\n";
				else cout<<"Yes\n";
			}
			else{
				int g=gcd(abs(ap.y),abs(bp.y));
				if(ao.y%g)cout<<"No\n";
				else cout<<"Yes\n";
			}
		}
	}
	else cout<<"No\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	// init();
	cin>>Tc;
	for(int cs=1;cs<=Tc;cs++){
		solve(cs);
	}
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
	return 0;
}