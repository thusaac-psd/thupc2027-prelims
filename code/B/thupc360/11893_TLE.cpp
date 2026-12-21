#include<bits/stdc++.h>
#define M 16000009
#define SZ 1 << 24
#define ll long long
#define ull unsigned long long
#define N 200009
#define pb push_back
using namespace std;
// const ll p = 10000000000000061LL;
const ll base = 13331LL;
bool Mbe;
int n,tot, f[M], g[M], le[N];
string s[N];
// vector<int> f[N],g[N];
ull pw[M];
int id[M],di[N],l[M],r[M], lp[N];
unordered_map<ull, int> mp;
//https://www.cnblogs.com/chang-room/p/15365153.html
// struct Hash_Table {
// 	ull ky[SZ];
// 	int ne[SZ],h[SZ],idx, ct[SZ];
// 	int insert(ull u){
// 		int c = u & (SZ - 1);
// 		for (int i = h[c]; i;i = ne[i])
// 			if (ky[i] == u) return n + i;
// 		++tot;
// 		ne[++idx] = h[c], h[c] = idx, ky[idx] = u;
// 		assert(++ct[c] <= 50);
// 		return idx + n;
// 	}
// 	int qry(ull u) {
// 		int c = u & (SZ - 1);
// 		for (int i = h[c]; i;i = ne[i])
// 			if (ky[i] == u) return n+i;
// 		return -1;
// 	}
// } ID;
bitset<M> vis;
int cnt,lim;
void upd(int x){
	if(x<=n){
		if(!vis[x]){
			++cnt;vis[x]=1; assert(lim);
			for(int i=lim-1;i<le[x];i++){
				int y=g[lp[x] + i];
				if(y>0&&!vis[y])upd(y);
			}
		}
		else if(le[x]>=lim){
			assert(lim);
			int y=g[lp[x] + lim - 1];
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
	if(flag)for(int i=1;i< lp[n + 1];i++)swap(f[i], g[i]);
	for (int i = 0; i < M; i++) r[i] = 0, vis[i] = 0;
	for(int i=1;i<=n;i++){
		for (int j = lp[i]; j < lp[i] + le[i]; ++j) {
			if(f[j]>0)r[f[j]]++;
		}
	}
	for(int i=n+1;i<=tot;i++)l[i]=r[i-1]+1,r[i]+=r[i-1];
	for(int i=1;i<=n;i++){
		for (int j = lp[i]; j < lp[i] + le[i]; ++j) {
			if(f[j]>0) id[l[f[j]]] = i, ++l[f[j]];
		}
	}
	
	vis[1]=1, cnt=1;
	for(int _=le[di[1]];_;--_){
		lim=_;
		for(int t=1;t<=n;t++){
			int i=di[t];
			if(le[i]<_)break;
			if(vis[i])upd(i);
		}
		if(cnt==n)return _;
	}
	return 0;
}
int tott;
ull all[M];
bool Meb;
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;tot=n;
	for(int i=1;i<=n;i++)cin>>s[i],di[i]=i;
	sort(di+1,di+n+1,[&](int x,int y){return le[x]>le[y];});
	lp[1] = 1;
	for(int i=1;i<=n;i++){
		le[i] = s[i].size();
		ull t=0;lp[i + 1] = lp[i] + le[i];
		for(int j=0;j<le[i];j++){
			t = t * base + s[i][j] - 'a' + 1;
			all[++tott] = t;
			// if (!mp.count(t)) mp[t] = ++tot;
			// f[j + lp[i]] = mp[t];
		}
	}
	sort(all + 1, all + tott + 1);
	tott = unique(all + 1, all + tott + 1) - all - 1;
	pw[0]=1;for(int i=1;i<M;i++)pw[i]=pw[i-1]*base;
	tot += tott;
	for(int i=1;i<=n;i++){
		ull t=0, t2 = 0;
		for(int j=0;j<le[i];j++){
			t = t * base + s[i][j] - 'a' + 1;
			f[j + lp[i]] = lower_bound(all + 1, all + tott + 1, t) - all + n;
			t2=t2+pw[j]*(s[i][le[i]-j-1] - 'a' + 1);
			int p = lower_bound(all + 1, all + tott + 1, t2) - all;
			g[j + lp[i]] = all[p] == t2 ? p + n : 0;
			// if (!mp.count(t)) mp[t] = ++tot;
			// f[j + lp[i]] = mp[t];
		}
	}
	// assert(n < 100000);
	int ans=work(0);
	if(ans)ans=min(ans,work(1));
	cout<<ans<<"\n";
	
	// cerr << fabs(&Mbe - &Meb) / 1024.0 / 1024.0 << "MB\n";
	return 0;
}