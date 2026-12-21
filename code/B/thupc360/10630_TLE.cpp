#include<bits/stdc++.h>
#define M 16000009
#define SZ 1 << 24
#define ll long long
#define N 200009
#define pb push_back
using namespace std;
const ll p = 10000000000000061LL;
const ll base = 131LL;
bool Mbe;
int n,tot;
string s[N];
vector<int> f[N],g[N];
ll pw[M];
int id[M],di[N],l[M],r[M];
//https://www.cnblogs.com/chang-room/p/15365153.html
struct Hash_Table {
	ll ky[SZ];
	int ne[SZ],h[SZ],idx;
	int insert(ll u){
		int c = u & (SZ - 1);
		for (int i = h[c]; i;i = ne[i])
			if (ky[i] == u) return n + i;
		++tot;
		ne[++idx] = h[c], h[c] = idx, ky[idx] = u;
		return idx + n;
	}
	int qry(ll u) {
		int c = u & (SZ - 1);
		for (int i = h[c]; i;i = ne[i])
			if (ky[i] == u) return n+i;
		return -1;
	}
} ID;
bitset<M> vis;
int cnt,lim;
void upd(int x){
	if(x<=n){
		if(!vis[x]){
			++cnt;vis[x]=1;
			for(int i=lim-1;i<s[x].size();i++){
				int y=g[x][i];
				if(y>0&&!vis[y])upd(y);
			}
		}
		else if(s[x].size()>=lim){
			int y=g[x][lim-1];
			if(y>0&&!vis[y])upd(y);
		}
	}
	else{
		assert(!vis[x]);
		vis[x]=1;
		for(int y=r[x-1]+1;y<=r[x];y++)if(!vis[id[y]])upd(id[y]);
	}
}
int work(bool flag){
	if(flag)for(int i=1;i<=n;i++)for (int j = 0; j < s[i].size(); ++j) swap(f[i][j], g[i][j]);
	for (int i = 0; i < M; i++) r[i] = 0, vis[i] = 0;
	for(int i=1;i<=n;i++){
		for(int x:f[i])if(x>0)r[x]++;
	}
	for(int i=n+1;i<=tot;i++)l[i]=r[i-1]+1,r[i]+=r[i-1];
	for(int i=1;i<=n;i++){
		for(int x:f[i])if(x>0)id[l[x]]=i,++l[x];
	}
	vis[1]=1, cnt=1;
	for(int _=s[di[1]].size();_;--_){
		lim=_;
		for(int t=1;t<=n;t++){
			int i=di[t];
			if(s[i].size()<_)break;
			if(vis[i])upd(i);
		}
		if(cnt==n)return _;
	}
	return 0;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;tot=n;
	for(int i=1;i<=n;i++)cin>>s[i],di[i]=i;
	sort(di+1,di+n+1,[](int x,int y){return s[x].size()>s[y].size();});
	for(int i=1;i<=n;i++){
		int m=s[i].size();
		ll t=0;f[i].resize(m);
		for(int j=0;j<m;j++){
			t=(t*base+s[i][j] - 'a' + 1)%p;
			f[i][j] = ID.insert(t);
		}
	}
	pw[0]=1;for(int i=1;i<M;i++)pw[i]=pw[i-1]*base%p;
	for(int i=1;i<=n;i++){
		int m=s[i].size();
		ll t=0;g[i].resize(m);
		for(int j=0;j<m;j++){
			t=(t+pw[j]*(s[i][m-j-1] - 'a' + 1))%p;
			g[i][j]=ID.qry(t);
		}
		id[i]=i;
	}
	assert(clock() * 1000.0 / CLOCKS_PER_SEC < 2500);
	int ans=work(0);
	if(ans)ans=min(ans,work(1));
	cout<<ans<<"\n";return 0;
}