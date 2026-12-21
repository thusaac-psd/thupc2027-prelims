#include<bits/stdc++.h>
#define ll long long
#define mxn 200003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define ld long double
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline ll read(){
	ll x=0;bool flag=true;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')flag=false;ch=getchar();}
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return flag?x:-x;
}
int T,n,m1,m2;
vector<int>f[64][40];
ll sm,c[40],a[mxn];
bool fl;
vector<vector<int>>ans;
inline void add(ll x,int id){
	int c1=0,c2=0;
	while(x%2==0)c1++,x>>=1;
	while(x%3==0)c2++,x/=3;
	if(x>1)fl=1;
	m1=max(m1,c1),m2=max(m2,c2);
	f[c1][c2].pb(id);
}
inline void work3(int x,int y){
	int p=1e9;
	vector<int>d;
	rept(i,0,3){
		d.pb(f[x][y].back());
		p=min(p,f[x][y].back());
		f[x][y].pop_back();
	}
	ans.pb(d);
	f[x][y-1].pb(p);
}
inline void work2(int x,int y){
	int p=1e9;
	vector<int>d;
	rept(i,0,2){
		d.pb(f[x][y].back());
		p=min(p,f[x][y].back());
		f[x][y].pop_back();
	}
	ans.pb(d);
	f[x-1][y].pb(p);
}
void solve(){
	n=read(),sm=0;
	rep(i,1,n)a[i]=read(),sm+=a[i];
	rept(i,0,63)rept(j,0,40)f[i][j].clear();
	m1=m2=0;
	fl=0;
	rep(i,1,n){
		if(sm%a[i]){
			puts("No");
			return;
		}
		add(sm/a[i],i);
		if(fl){
			puts("No");
			return;
		}
	}
	ans.clear();
	drep(i,m1,1){
		rep(j,0,m2){
			if(c[j]*3>n){
				puts("No");
				return;
			}
			int ct=(int)f[i][j].size()-c[j]*3;
			if(ct<=0)c[j+1]=-ct;
			else if(ct&1)c[j+1]=1;
			else c[j+1]=0;
		}
		if(c[m2+1]){
			puts("No");
			return;
		}
		drep(j,m2,0){
			rept(k,0,c[j])work3(i,j);
			while(f[i][j].size())work2(i,j);
		}
	}
	drep(j,m2,1){
		if(f[0][j].size()%3){
			puts("No");
			return;
		}
		while(f[0][j].size())work3(0,j);
	}
	puts("Yes");
	cout<<ans.size()<<'\n';
	for(auto &i:ans){
		cout<<i.size()<<' ';
		for(auto j:i)cout<<j<<' ';
		cout<<'\n';
	}
}
signed main(){
	T=read();
	while(T--)solve();
	return 0;
}