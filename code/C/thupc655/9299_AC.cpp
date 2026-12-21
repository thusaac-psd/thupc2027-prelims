#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define mk make_pair
#define lowbit(x) (x&(-x))
#define pb emplace_back
#define pr pair<int,int>
#define let const auto
#define all(A) A.begin(),A.end()
int read(){
	int x=0,f=1; char c=getchar();
	while(('0'>c||c>'9')&&c!='-') c=getchar();
	if(c=='-') f=0,c=getchar();
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return f?x:-x;
}
const int N=1e5+5;
const ll inf=2e18;
int n,m;
int d[N],bl[N];
ll t[N];


//Segment 1
int Min[N<<2],tag[N<<2];
#define ls (k<<1)
#define rs (ls|1)
void upd(int k,int v){
	Min[k]+=v,tag[k]+=v;
}
void pushdown(int k){
	upd(ls,tag[k]),upd(rs,tag[k]);
	tag[k]=0;
}
void build(int k,int l,int r){
	if(l==r) return Min[k]=l,void();
	int mid=(l+r)>>1;
	build(ls,l,mid),build(rs,mid+1,r);
	Min[k]=min(Min[ls],Min[rs]);
} 
void modify(int l,int r,int x,int y,int k,int v){
	if(x==l&&r==y) return upd(k,v);
	pushdown(k); int mid=(l+r)>>1;
	if(x<=mid) modify(l,mid,x,min(y,mid),ls,v);
	if(y>mid) modify(mid+1,r,max(x,mid+1),y,rs,v);
	Min[k]=min(Min[ls],Min[rs]);
}
int ask(int k,int l,int r){
	if(Min[k]>0) return l; 
	if(l==r) return l+1;
	int mid=(l+r)>>1; pushdown(k);
	if(Min[rs]==0) return ask(rs,mid+1,r);
	return ask(ls,l,mid);
}
int findfirst(int k,int l,int r,int u){
	if(Min[k]>0) return n+1;
	if(l==r) return Min[k]==0?l:n+1;
	int mid=(l+r)>>1; pushdown(k);
	if(u<=mid){
		int p=findfirst(ls,l,mid,u);
		if(p!=n+1) return p;
	} 
	return findfirst(rs,mid+1,r,u);
}
// Segment 2
// d[i] 在一个区间中 t[i] 的最大值 
multiset <pair <ll,int> > s[N<<2],s2[N<<2];
pair <ll,int> Maxs[N<<2], Mins[N<<2];
void insert(int k,int l,int r,int u, pair<ll,int> val,int delta=1,int delta2=0){
	if(l==r){
		if(delta==1) s[k].insert(val);
		else if(delta==-1) s[k].erase(s[k].find(val));
		if(delta2==1) s2[k].insert(val);
		else if(delta2==-1) s2[k].erase(s2[k].find(val));
		Maxs[k]=(s[k].empty()?make_pair(0ll,0):*s[k].rbegin());
		Mins[k]=(s2[k].empty()?make_pair(inf+114514,0):*s2[k].begin());
		return; 
	}
	int mid=(l+r)>>1;
	u<=mid? insert(ls,l,mid,u,val,delta,delta2):insert(rs,mid+1,r,u,val,delta,delta2); 
	Maxs[k]=max(Maxs[ls],Maxs[rs]),Mins[k]=min(Mins[ls],Mins[rs]);
} 
pair <ll,int> query(int l,int r,int x,int y,int k){
	if(l==x&&r==y) return Maxs[k];
	int mid=(l+r)>>1;
	if(y<=mid) return query(l,mid,x,y,ls);
	if(x>mid) return query(mid+1,r,x,y,rs);
	return max(query(l,mid,x,mid,ls),query(mid+1,r,max(x,mid+1),y,rs));
}
pair <ll,int> querymin(int l,int r,int x,int y,int k){
	if(l==x&&r==y) return Mins[k];
	int mid=(l+r)>>1;
	if(y<=mid) return querymin(l,mid,x,y,ls);
	if(x>mid) return querymin(mid+1,r,x,y,rs);
	return min(querymin(l,mid,x,mid,ls),querymin(mid+1,r,max(x,mid+1),y,rs));
}


bool tryupd(){
	int pos=ask(1,0,n);
	if(pos==n+1) return 0;
	auto o=query(0,n,pos,n,1);
	if(o.second==0) return 0;
//	cerr<<pos<<' '<<o.second<<'\n'; 
	insert(1,0,n,d[o.second],o,-1,1);
	modify(0,n,d[o.second],n,1,-1);
	bl[o.second]=1;
//	cerr<<Min[1]<<'\n';
	return 1;
}
void printans(){
	ll ans=query(0,n,0,n,1).first;
	printf("%lld\n",ans==inf?-1ll:ans);
}
void replace(int i){
	if(d[i]==0) return;
	int p=findfirst(1,0,n,d[i]);
	if(p==n+1){
		tryupd();
		return;
	}
	int x=querymin(0,n,1,p,1).second;
	if(x&&t[x]<t[i]){
		bl[x]=0;
		modify(0,n,d[x],n,1,1);
		insert(1,0,n,d[x],make_pair(t[x],x),1,-1);
		tryupd();
	}
}
int id[N]; 
int main(){
	n=read(),m=read();
	fill(Mins,Mins+(N<<2),make_pair(inf+114514,0));
	for(int i=1; i<=n; i++){
		ll u;
		scanf("%lld%lld",&u,&t[i]);
		d[i]=max(0ll,n-u);
		if(t[i]==-1) t[i]=inf;
		insert(1,0,n,d[i],make_pair(t[i],i),1,0);
	}
	build(1,0,n); 
//	cerr<<"### "<<Min[1]<<'\n'; 
	while(tryupd());
	printans();
	while(m--){
		int id;
		ll u,T;
		scanf("%d%lld%lld",&id,&u,&T);
		if(bl[id]==0){
			insert(1,0,n,d[id],make_pair(t[id],id),-1,0);
		}
		else{
			bl[id]=0;
			modify(0,n,d[id],n,1,1);
			insert(1,0,n,d[id],make_pair(t[id],id),0,-1);
		}
		while(tryupd());
		d[id]=max(0ll,n-u); t[id]=(T==-1ll?inf:T);
		insert(1,0,n,d[id],make_pair(t[id],id),1);
		replace(id);
		printans();
	} 
	
	return 0;
}
