#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>
#define p 10000000000000061ll
#define base 131ll
#define M 15000009
#define ll long long
#define N 150009
#define pb push_back
using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;
int n,m=0x3f3f3f3f,tot;
string s[N];
vector<int> f[N],g[N];
ll pw[M];
int id[N],di[N],l[N+M],r[N+M];
__gnu_pbds::gp_hash_table<ll,int> ID;
bitset<N+M> vis;
bool cmp1(int x,int y){
	for(int i=0;i<m;i++){
		if(s[x][i]!=s[y][i]){
			return s[x][i]<s[y][i];
		}
	}
	return 0;
}
bool cmp2(int x,int y){
	int u=s[x].size(),v=s[y].size();
	for(int i=m;i;--i){
		if(s[x][u-i]!=s[y][v-i]){
			return s[x][u-i]<s[y][v-i];
		}
	}
	return 0;
}
int cnt;
void upd(int x,int lim){
	if(x<=n){
		if(!vis[x]){
			++cnt;
			for(int i=lim-1;i<m;i++){
				int y=g[x][i];
				if(y>0&&!vis[y])upd(y,lim);
			}
		}
		else{
			int y=g[x][lim-1];
			if(y>0&&!vis[y])upd(y,lim);
		}
	}
	else{
		vis[x]=1;
		for(int y=l[x];y<=r[x];y++)if(!vis[id[y]])upd(id[y],lim);
	}
}
int work(bool flag){
	sort(id+1,id+n+1,flag?cmp2:cmp1);
	for(int i=1;i<=tot;i++)l[i]=n+1,r[i]=0,vis[i]=0;
	for(int i=1;i<=n;i++){
		for(int j=0;j<m;j++){
			int x=f[id[i]][j];
			if(x<0)continue;
			l[x]=min(l[x],i);
			r[x]=max(r[x],i);
		}
	}
	int ans=m;vis[1]=cnt=1;
	for(int _=m;_;--_){
		for(int i=1;i<=n;i++)if(vis[i])upd(i,_);
		if(cnt==n)return _;
	}
	return 0;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;tot=n;
	for(int i=1;i<=n;i++){cin>>s[i];int t=s[i].size();m=min(m,t);}
	for(int i=1;i<=n;i++){
		ll t=0;f[i].resize(min(m,(int)s[i].size()));
		for(int j=0;j<m;j++){
			t=(t*base+s[i][j])%p;
			if(!ID[t])ID[t]=++tot;
			f[i][j]=ID[t];
		}
	}
	pw[0]=1;for(int i=1;i<m;i++)pw[i]=pw[i-1]*base%p;
	for(int i=1;i<=n;i++){
		int len=s[i].size();
		ll t=0;g[i].resize(min(m,len));
		for(int j=0;j<m;j++){
			t=(t+pw[j]*s[i][len-j-1])%p;
			if(ID.find(t)!=ID.end())g[i][j]=ID[t];
			else g[i][j]=-1;
		}
		id[i]=i;
	}
	int ans=min(work(0),work(1));
	cout<<ans<<"\n";return 0;
}