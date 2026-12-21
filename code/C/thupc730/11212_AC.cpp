#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pli pair<ll,int>
const int N = 1e5+5;
const ll inf = 2e18;
const pli maxs = pair(inf+1,0),mins = pair(-1ll,-1);
int n,q,m;
int sta[N],cur[N];
ll curt[N];
struct SegTreeP{
	int mn[N<<2],lz[N<<2];
	void build(int u,int l,int r){
		lz[u] = 0;
		if(l==r){
			mn[u] = l;
			return ;
		}
		int mid = l+r>>1;
		build(u<<1,l,mid),build(u<<1|1,mid+1,r);
		mn[u] = min(mn[u<<1],mn[u<<1|1]);
	}
	void apply(int u,int v){mn[u]+=v,lz[u]+=v;}
	void push_down(int u){
		if(!lz[u]) return ;
		apply(u<<1,lz[u]),apply(u<<1|1,lz[u]);
		lz[u] = 0;
	}
	void range_add(int u,int l,int r,int x,int y,int v){
		if(x<=l&&r<=y){
			apply(u,v);
			return ;
		}
		push_down(u);
		int mid = l+r>>1;
		if(x<=mid) range_add(u<<1,l,mid,x,y,v);
		if(mid<y) range_add(u<<1|1,mid+1,r,x,y,v);
		mn[u] = min(mn[u<<1],mn[u<<1|1]);
	}
	int find_fz(int u,int l,int r,int x){
		if(r<x||mn[u]>0) return -1;
		if(l==r) return l;
		push_down(u);
		int mid = l+r>>1;
		int res = find_fz(u<<1,l,mid,x);
		if(res!=-1) return res;
		return find_fz(u<<1|1,mid+1,r,x);
	}
	int find_lz(int u,int l,int r){
		if(mn[u]>0) return 0;
		if(l==r) return l;
		push_down(u);
		int mid = l+r>>1;
		if(mn[u<<1|1]==0) return find_lz(u<<1|1,mid+1,r);
		else return find_lz(u<<1,l,mid);
	}
}sgp;
struct SegTreeI{
	set<pli> buc[N];
	pli t[N<<2];
	void build(int u,int l,int r){
		t[u] = maxs;
		if(l==r) return ;
		int mid = l+r>>1;
		build(u<<1,l,mid),build(u<<1|1,mid+1,r);
	}
	void update(int u,int l,int r,int p){
		if(l==r){
			t[u] = buc[p].empty()?maxs:*buc[p].begin();
			return ;
		}
		int mid = l+r>>1;
		if(p<=mid) update(u<<1,l,mid,p);
		else update(u<<1|1,mid+1,r,p);
		t[u] = min(t[u<<1],t[u<<1|1]);
	}
	void add(int d,const pli& v){
		buc[d].insert(v);
		update(1,1,m,d);
	}
	void erase(int d,const pli& v){
		buc[d].erase(v);
		update(1,1,m,d);
	}
	pli query_min(int u,int l,int r,int x,int y){
		if(x<=l&&r<=y) return t[u];
		int mid = l+r>>1;
		pli res = maxs;
		if(x<=mid) res = min(res,query_min(u<<1,l,mid,x,y));
		if(mid<y) res = min(res,query_min(u<<1|1,mid+1,r,x,y));
		return res;
	}
}sgi;
struct SegTreeU{
	set<pli> buc[N];
	pli t[N<<2];
	void build(int u,int l,int r){
		t[u] = mins;
		if(l==r) return ;
		int mid = l+r>>1;
		build(u<<1,l,mid),build(u<<1|1,mid+1,r);
	}
	void update(int u,int l,int r,int p){
		if(l==r){
			t[u] = buc[p].empty()?mins:*buc[p].rbegin();
			return ;
		}
		int mid = l+r>>1;
		if(p<=mid) update(u<<1,l,mid,p);
		else update(u<<1|1,mid+1,r,p);
		t[u] = max(t[u<<1],t[u<<1|1]);
	}
	void add(int d,const pli& v){
		buc[d].insert(v);
		update(1,0,m,d);
	}
	void erase(int d,const pli& v){
		buc[d].erase(v);
		update(1,0,m,d);
	}
	pli query_max(int u,int l,int r,int x,int y){
		if(x<=l&&r<=y) return t[u];
		int mid = l+r>>1;
		pli res = mins;
		if(x<=mid) res = max(res,query_max(u<<1,l,mid,x,y));
		if(mid<y) res = max(res,query_max(u<<1|1,mid+1,r,x,y));
		return res;
	}
}sgu;
void insert_dog(int idx,ll c,ll t){
	ll mp = (t==-1?inf:t);
	curt[idx] = mp;
	if(c==0){
		sta[idx] = 0,cur[idx] = -1;
		return ;
	}
	int d = c>=n?0:n-c;
	cur[idx] = d;
	pli px = pair(mp,idx);
	if(d==0){
		sta[idx] = 2;
		sgu.add(0,px);
		return ;
	}
	int p = sgp.find_fz(1,1,m,d);
	if(p==-1){
		sta[idx] = 1;
		sgi.add(d,px);
		sgp.range_add(1,1,m,d,m,-1);
	}
	else{
		pli py = sgi.query_min(1,1,m,1,p);
		if(px>py){
			int y = py.second;
			int dy = cur[y];
			sgi.erase(dy,py);
			sgp.range_add(1,1,m,dy,m,1);
			sta[y] = 2;
			sgu.add(dy,py);
			sta[idx] = 1;
			sgi.add(d,px);
			sgp.range_add(1,1,m,d,m,-1);
		}
		else{
			sta[idx] = 2;
			sgu.add(d,px);
		}
	}
}
void remove_dog(int idx){
	if(sta[idx]==0) return ;
	int d = cur[idx];
	pli px = pair(curt[idx],idx);
	if(sta[idx]==2){
		sgu.erase(d,px);
		sta[idx] = 0;
		return ;
	}
	sgi.erase(d,px);
	sgp.range_add(1,1,m,d,m,1);
	sta[idx] = 0;
	int qp = sgp.find_lz(1,1,m);
	if(qp<m){
		pli py = sgu.query_max(1,0,m,qp+1,m);
		if(py.first!=-1){
			int y = py.second;
			int dy = cur[y];
			sgu.erase(dy,py);
			sta[y] = 1;
			sgi.add(dy,py);
			sgp.range_add(1,1,m,dy,m,-1);
		}
	}
}
ll get_ans(){
	ll mx = sgu.t[1].first;
	if(mx==-1) return 0;
	if(mx==inf) return -1;
	return mx;
}
int main(){
	cin >> n >> q;
	if(n==1){
		ll c,t;
		cin >> c >> t;
		cout << (c==0?0:t) << '\n';
		for(int i = 1;i<=q;i++){
			int idx;
			cin >> idx >> c >> t;
			cout << (c==0?0:t) << '\n';
		}
		return 0;
	}
	m = n-1;
	sgp.build(1,1,m);
	sgi.build(1,1,m);
	sgu.build(1,0,m);
	for(int i = 1;i<=n;i++){
		ll c,t;
		cin >> c >> t;
		insert_dog(i,c,t);
	}
	cout << get_ans() << '\n';
	for(int i = 1;i<=q;i++){
		int idx;
		ll c,t;
		cin >> idx >> c >> t;
		remove_dog(idx);
		insert_dog(idx,c,t);
		cout << get_ans() << '\n';
	}
	return 0;
}