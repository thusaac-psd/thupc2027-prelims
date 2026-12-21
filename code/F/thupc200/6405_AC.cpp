#include<bits/stdc++.h>
#define bll __int128
#define ull unsigned long long
#define ll long long
#define uint unsigned
#define pb push_back
#define mkp make_pair
#define fi first
#define se second
#define inf 1000000000
#define infll 1000000000000000000ll
#define pii pair<int,int>
#define rep(i,a,b,c) for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c) for(int i=(a);i>=(b);i-=(c))
#define F(i,a,b) for(int i=a,i##end=b;i<=i##end;i++)
#define dF(i,a,b) for(int i=a,i##end=b;i>=i##end;i--)
#define SZ(x) ((int)x.size())
#define all(x) x.begin(),x.end()
using namespace std;
bool ST;
void fre(){
	// freopen(".in","r",stdin),freopen(".out","w",stdout);
}
inline int lowbit(int x){ return x&(-x); }
template<typename T>inline void chkmax(T &x,const T &y){ x=std::max(x,y); }
template<typename T>inline void chkmin(T &x,const T &y){ x=std::min(x,y); }
const int mod=998244353,maxn=200005;
int n;
ll a[maxn];
pair<pii,ll>Divide(ll x){
	int a=0,b=0;
	while(!(x&1))++a,x>>=1;
	while(x%3==0)++b,x/=3;
	return {mkp(a,b),x};
}
pii b[maxn];
const int NR=61,MR=39;
set<int>st[NR][MR];
ll pw[MR];
vector<int>tmp[MR];
void solve(){
	cin>>n,pw[0]=1;
	F(i,1,MR-1)pw[i]=pw[i-1]+pw[i-1]+pw[i-1];
	F(i,1,n)cin>>a[i];
	F(i,0,NR-1)F(j,0,MR-1)st[i][j].clear();
	ll sum=0;
	F(i,1,n)sum+=a[i];
	ll t=Divide(sum).se;
	int lx=Divide(sum).fi.fi,ly=Divide(sum).fi.se;
	int mnx=inf,mxx=0;
	F(i,1,n){
		auto[x,y]=Divide(a[i]);
		if(y!=t)return cout<<"No\n",void();
		st[x.fi][x.se].insert(i);
		if(x.fi>lx||x.se>ly)return cout<<"No\n",void();
		chkmin(mnx,x.fi),chkmax(mxx,x.fi);
	}
	vector<array<int,3>>ans;
	F(i,mnx,mxx-1)dF(j,MR-1,0)if(!st[i][j].empty()){
		while(SZ(st[i][j])>1){
			int x=*st[i][j].begin();st[i][j].erase(x);
			int y=*st[i][j].begin();st[i][j].erase(y);
			ans.push_back({x,y,0});
			st[i+1][j].insert(min(x,y));
		}
		if(st[i][j].empty())continue;
		bool fl=0;
		F(k,0,j)tmp[k].clear();
		tmp[j].push_back(*st[i][j].begin());
		ll su=0;
		int pos=0;
		dF(k,j-1,0){
			if(su+pw[k]*SZ(st[i][k])>=pw[j]){
				fl=1,pos=k;
				while(!st[i][k].empty()&&su<pw[j]){
					int x=*st[i][k].begin();st[i][k].erase(x);
					tmp[k].push_back(x),su+=pw[k];
				}
				break;
			}
			while(!st[i][k].empty()){
				int x=*st[i][k].begin();st[i][k].erase(x);
				tmp[k].push_back(x),su+=pw[k];
			}
		}
		if(!fl)return cout<<"No\n",void();
		F(k,pos,j){
			if(k==j){
				int x=tmp[k][0],y=tmp[k][1];
				st[i+1][j].insert(min(x,y));
				ans.push_back({x,y,0});
				continue;
			}
			while(!tmp[k].empty()){
				int x=tmp[k].back();tmp[k].pop_back();
				int y=tmp[k].back();tmp[k].pop_back();
				int z=tmp[k].back();tmp[k].pop_back();
				ans.push_back({x,y,z});
				tmp[k+1].push_back(min(x,min(y,z)));
			}
		}
	}
	vector<int>stk;
	int mx=0;
	F(i,0,MR-1)if(!st[mxx][i].empty())mx=i;
	F(i,0,MR-1){
		while(!st[mxx][i].empty()){
			int u=*st[mxx][i].begin();st[mxx][i].erase(u);
			stk.push_back(u);
		}
		if(i>=mx&&__builtin_popcount(SZ(stk))==1)break;
		if(SZ(stk)%3)return cout<<"No\n",void();
		vector<int>nstk;
		for(int i=0;i<SZ(stk);i+=3){
			int x=stk[i],y=stk[i+1],z=stk[i+2];
			nstk.push_back(min(x,min(y,z))),ans.push_back({x,y,z});
		}
		nstk.swap(stk);
	}
	if(__builtin_popcount(SZ(stk))>1)return cout<<"No\n",void();
	while(SZ(stk)>1){
		vector<int>nstk;
		for(int i=0;i<SZ(stk);i+=2){
			int x=stk[i],y=stk[i+1];
			nstk.push_back(min(x,y)),ans.push_back({x,y,0});
		}
		nstk.swap(stk);
	}
	cout<<"Yes\n";
	cout<<SZ(ans)<<'\n';
	for(auto&[x,y,z]:ans){
		if(!z)cout<<"2 "<<min(x,y)<<' '<<max(x,y)<<'\n';
		else{
			int u=min(x,min(y,z)),v=max(x,max(y,z));
			cout<<"3 "<<u<<' '<<(x^y^z^u^v)<<' '<<v<<'\n';
		}
	}
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;cin>>T;
	F(____,1,T)solve();
	cerr<<"time used: "<<(double)clock()/CLOCKS_PER_SEC<<endl;
	cerr<<"memory used: "<<abs(&ST-&ED)/1024.0/1024.0<<" MB"<<endl;
}
// g++ thupcf.cpp -o a -std=c++14 -O2