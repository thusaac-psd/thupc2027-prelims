#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
} 
const int INF=2e18; 
int n,q,c[100010],t[100010];
bool flag[100010]; 
vector<int> vec[100010];
priority_queue<pii,vector<pii>,greater<pii>> pq;
set<pii> S[1<<18];
int mn[1<<18],tag[1<<18];
void build(int u,int l,int r){
	if(l==r){
		mn[u]=n-r;
		return;
	}
	int mid=(l+r)>>1;
	build(u<<1,l,mid);
	build(u<<1|1,mid+1,r);
	mn[u]=min(mn[u<<1],mn[u<<1|1]); 
	return;
}
inline void puttag(int u,int x){
	mn[u]+=x,tag[u]+=x;
	return;
}
inline void pushdown(int u){
	if(!tag[u]) return;
	puttag(u<<1,tag[u]);
	puttag(u<<1|1,tag[u]);
	tag[u]=0;
	return;
}
void add(int u,int l,int r,int L,int R,int x){
	if(L<=l&&r<=R){
		puttag(u,x);
		return;
	}
	pushdown(u);
	int mid=(l+r)>>1;
	if(L<=mid) add(u<<1,l,mid,L,R,x);
	if(R>mid) add(u<<1|1,mid+1,r,L,R,x);
	mn[u]=min(mn[u<<1],mn[u<<1|1]);
	return;
}
int quemn(int u,int l,int r,int L,int R){
	if(L<=l&&r<=R) return mn[u];
	pushdown(u);
	int mid=(l+r)>>1;
	if(R<=mid) return quemn(u<<1,l,mid,L,R);
	if(L>mid) return quemn(u<<1|1,mid+1,r,L,R);
	return min(quemn(u<<1,l,mid,L,R),quemn(u<<1|1,mid+1,r,L,R));
}
void insert(int u,int l,int r,int x,pii y){
	S[u].insert(y);
	if(l==r) return;
	int mid=(l+r)>>1;
	if(x<=mid) insert(u<<1,l,mid,x,y);
	else insert(u<<1|1,mid+1,r,x,y);
	return;
}
void erase(int u,int l,int r,int x,pii y){
	S[u].erase(y);
	if(l==r) return;
	int mid=(l+r)>>1;
	if(x<=mid) erase(u<<1,l,mid,x,y);
	else erase(u<<1|1,mid+1,r,x,y);
	return;
}
pii quemx(int u,int l,int r,int L,int R){
	if(L<=l&&r<=R){
		if(!S[u].size()) return {0,0};
		return *S[u].rbegin();
	}
	int mid=(l+r)>>1;
	if(R<=mid) return quemx(u<<1,l,mid,L,R);
	if(L>mid) return quemx(u<<1|1,mid+1,r,L,R);
	return max(quemx(u<<1,l,mid,L,R),quemx(u<<1|1,mid+1,r,L,R));
}
void solve(){
	n=read(),q=read();
	for(int i=1;i<=n;i++){
		c[i]=read(),t[i]=read();
		if(t[i]==-1) t[i]=INF; 
		if(c[i]<n){
			vec[c[i]].push_back(i);
		}
	} 
	for(int i=n-1;i>=1;i--){
		for(auto x:vec[i]){
			flag[x]=1;
			pq.push({t[x],x});
		}
		while(pq.size()>n-i){
			pii N=pq.top();
			pq.pop();
			flag[N.second]=0;
		}
	}
	build(1,0,n);
	int ans=0;
	for(int i=1;i<=n;i++){
		if(!flag[i]){
			ans=max(ans,t[i]);
			insert(1,0,n,min(n,c[i]),{t[i],i});
		}else{
			add(1,0,n,1,c[i],-1);
		}
	}
	printf("%lld\n",(ans==INF)?-1:ans);
	while(q--){
		int id=read(),C=read(),T=read();
		if(T==-1) T=INF;
		if(flag[id]){
			flag[id]=0;
			add(1,0,n,1,c[id],1);
		}else{
			erase(1,0,n,min(n,c[id]),{t[id],id});
		}
		c[id]=C,t[id]=T;
		insert(1,0,n,min(n,c[id]),{t[id],id});
		while(1){
			int L=0,R=n-1;
			while(L!=R){
				int mid=(L+R+1)>>1;
				if(quemn(1,0,n,1,mid)>0) L=mid;
				else R=mid-1;
			}
			pii P=quemx(1,0,n,0,R);
			if(P==make_pair(0ll,0ll)) break;
			erase(1,0,n,c[P.second],P);
			add(1,0,n,1,c[P.second],-1);
		}
		int ans=quemx(1,0,n,0,n).first;
		printf("%lld\n",(ans==INF)?-1:ans);
	} 
	return;
} 
signed main(){
	
	int T=1;
	while(T--) solve();
	return 0;
}