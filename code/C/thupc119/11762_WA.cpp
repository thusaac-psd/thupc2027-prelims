#include<iostream>
#include<set>
#include<algorithm>
using std::cin,std::cout;
int n,q,book[100010],p[100010];
long long c[100010],t[100010];
int tr[400010],tag[400010];
void build(int x=1,int l=0,int r=n){
	tr[x]=l;
	if(l==r) return;
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	build(ls,l,mid),build(rs,mid+1,r);
}
void add(int p,int v,int x=1,int l=0,int r=n){
	if(l==p) return tag[x]+=v,tr[x]+=v,void();
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(tag[x]) tr[ls]+=tag[x],tr[rs]+=tag[x],tag[ls]+=tag[x],tag[rs]+=tag[x],tag[x]=0;
	if(p<=mid) add(p,v,ls,l,mid),tag[rs]+=v,tr[rs]+=v;
	else add(p,v,rs,mid+1,r);
	tr[x]=std::min(tr[ls],tr[rs]);
}
int check(int p,int x=1,int l=0,int r=n){
	if(l==p) return tr[x]>0;
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(tag[x]) tr[ls]+=tag[x],tr[rs]+=tag[x],tag[ls]+=tag[x],tag[rs]+=tag[x],tag[x]=0;
	if(p<=mid) return check(p,ls,l,mid)&&(tr[rs]>0);
	else return check(p,rs,mid+1,r);
}
int getl(int x=1,int l=0,int r=n){
	if(tr[x]>0) return l;
	if(l==r) return l+1;
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(tag[x]) tr[ls]+=tag[x],tr[rs]+=tag[x],tag[ls]+=tag[x],tag[rs]+=tag[x],tag[x]=0;
	if(tr[rs]>0)return getl(ls,l,mid);
	else return getl(rs,mid+1,r);
}
long long const inf=2e18;
std::multiset<std::pair<long long,int>> f[100010];
std::pair<long long,int> mx[400010]; 
void insert(int id,int p,long long v,int x=1,int l=0,int r=n){
	if(l==r) return f[l].emplace(v,id),mx[x]=(f[l].size()?*f[l].rbegin():std::make_pair(0ll,0)),void();
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(p<=mid) insert(id,p,v,ls,l,mid);
	else insert(id,p,v,rs,mid+1,r);
	mx[x]=std::max(mx[ls],mx[rs]);
}
void erase(int id,int p,long long v,int x=1,int l=0,int r=n){
	if(l==r) return f[l].extract(std::pair(v,id)),mx[x]=(f[l].size()?*f[l].rbegin():std::make_pair(0ll,0)),void();
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(p<=mid) erase(id,p,v,ls,l,mid);
	else erase(id,p,v,rs,mid+1,r);
	mx[x]=std::max(mx[ls],mx[rs]);
}
std::pair<long long,int> query(int p,int x=1,int l=0,int r=n){
	if(l==p) return mx[x];
	int mid=(l+r)>>1,ls=x<<1,rs=x<<1|1;
	if(p<=mid) return std::max(query(p,ls,l,mid),mx[rs]);
	else return query(p,rs,mid+1,r);
}
void remove(int p){
	if(book[p]==1){
		erase(p,std::max(0ll,c[p]),t[p]);
	}else{
		add(c[p],1);
		int u=query(getl()).second;
		if(u==0) return;
		book[u]=0;
		erase(u,std::max(0ll,c[u]),t[u]);
		add(c[u],-1);
	}
}
void update(int p){
	if(c[p]<=0||!check(c[p])) book[p]=1,insert(p,std::max(0ll,c[p]),t[p]);
	else book[p]=0,add(c[p],-1);
}
int main(){
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>n>>q;
	for(int i=1;i<=n;i++) cin>>c[i]>>t[i],c[i]=n-c[i],p[i]=i,t[i]=(t[i]==-1?inf:t[i]);
	build();
	std::sort(p+1,p+n+1,[](int x,int y){return t[x]>t[y];});
	for(int i=1;i<=n;i++) update(p[i]);
	cout<<(mx[1].first==inf?-1:mx[1].first)<<'\n';
	while(q--){
		int p;
		long long nc,nt;
		cin>>p>>nc>>nt;
		nc=n-nc,nt=(nt==-1?inf:nt);
		remove(p);
		c[p]=nc,t[p]=nt;
		update(p);
		cout<<(mx[1].first==inf?-1:mx[1].first)<<'\n';
	}
	return 0;
}