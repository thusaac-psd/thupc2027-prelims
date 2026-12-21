#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=2e6+5,inf=1e14;

long long n,a[N];
basic_string<signed> e[N];

struct gg{
	int x,y,s,ll;
	//x: +1 数量
	//y: -1 数量
	//s: 当前总和
	//ll: 斜率 =1 的部分还有多长，在这之后斜率为 +2 
}f[N];

void clean(){
	for(int i=0;i<=n+2;i++) a[i]=0,f[i]={0,0,0,0},e[i].clear();
	n=0;
}

int d,pp,qq;

int get(int xx,int yy,gg f){
	pp=max(0ll,xx-f.x),qq=max(0ll,yy-f.y);
	if(pp>qq) swap(pp,qq);
	//[0,pp] : -2
	//[pp+1,qq] : -1
	//[qq+1,) : 0
	
	//[0,f.ll] : +1
	//[f.ll+1,) : +2
	d=max(pp,min(qq,f.ll));
	f.x+=d,f.y+=d;
	return f.s+2*d-min(d,f.ll)-min(xx,f.x)-min(yy,f.y);
}

void dfs(int o,int fa){
	for(auto u:e[o]) if(u!=fa) dfs(u,o);
	if(a[o]>0) f[o]={a[o],0,a[o],0};
	else f[o]={0,-a[o],-a[o],0};
	for(auto u:e[o]) if(u!=fa){
		//二分什么时候斜率 <=0 
		int lp=1,rp=inf,ll=0,rr=0,mid;
		while(lp<=rp){
			mid=lp+rp>>1;
			int xx=f[o].x+mid,yy=f[o].y+mid;
			if(get(xx,yy,f[u])+2*mid-min(mid,f[o].ll)<=get(xx-1,yy-1,f[u])+2*(mid-1)-min(mid-1,f[o].ll)) ll=mid,lp=mid+1;
			else rp=mid-1;
		}
		//二分什么时候斜率 <=1
		lp=max(ll,1ll),rp=inf,mid;
		while(lp<=rp){
			mid=lp+rp>>1;
			int xx=f[o].x+mid,yy=f[o].y+mid;
			if(get(xx,yy,f[u])+2*mid-min(mid,f[o].ll)<=get(xx-1,yy-1,f[u])+2*(mid-1)+1-min(mid-1,f[o].ll)) rr=mid,lp=mid+1;
			else rp=mid-1;
		}
		f[o]={f[o].x+ll,f[o].y+ll,f[o].s+2*ll-min(ll,f[o].ll)+get(f[o].x+ll,f[o].y+ll,f[u]),rr-ll};
//		cout<<o<<" "<<u<<"  x:"<<f[o].x<<" y:"<<f[o].y<<" ll:"<<f[o].ll<<" s:"<<f[o].s<<"\n";
	}
}

void solve(){
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<f[1].s<<"\n";
}

signed main(){
	freopen("a.in","r",stdin);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--) solve(),clean();
}
