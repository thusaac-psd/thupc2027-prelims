#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll maxn=1e5+5,inf=1e19;//垃圾浮点 
ll n,q,a[maxn*4],laz[maxn*4];
set<pair<ll,ll>> b[maxn],r[maxn];//b 数量 c 时间 
ll bid[maxn*4],rid[maxn*4];
bool in[maxn];//存储查询当前狗在不在b 
struct dog{
	ll id,c,t,pos;
}d[maxn];
ll getmin(ll x,ll y){
	if(!x)return y;
	if(!y)return x;
	if(d[x].t<d[y].t)return x;
	else return y;
}
ll getmax(ll x,ll y){
	if(!x)return y;
	if(!y)return x;
	if(d[x].t>d[y].t)return x;
	else return y;
}
void pushup(ll rt){
    a[rt]=min(a[rt<<1],a[rt<<1|1]);
    bid[rt]=getmin(bid[rt<<1],bid[rt<<1|1]);
    rid[rt]=getmax(rid[rt<<1],rid[rt<<1|1]);
}
void build(ll rt,ll l,ll r){
    if(l==r){
        a[rt]=l;
        return;
    }
    ll mid=(l+r)/2;
    build(rt<<1,l,mid);
    build(rt<<1|1,mid+1,r);
    pushup(rt);
}
void pushdown(ll rt){
    laz[rt<<1]+=laz[rt];
    laz[rt<<1|1]+=laz[rt];

    a[rt<<1]+=laz[rt];
    a[rt<<1|1]+=laz[rt];

    laz[rt]=0;
}
void update(ll rt,ll l,ll r,ll L,ll R,ll k){
    if(L<=l && r<=R){
        laz[rt]+=k;
        a[rt]+=k;
        return;
    }

    if(laz[rt])pushdown(rt);
    ll mid=(l+r)/2;
    if(L<=mid)update(rt<<1,l,mid,L,R,k);
    if(R>mid)update(rt<<1|1,mid+1,r,L,R,k);
    pushup(rt);
}
//线段树引用个人云剪贴板https://www.luogu.com.cn/paste/0mxcu6ls 
void rf(ll rt,ll l,ll rr,ll x){
	if(l==rr){
		if(b[x].empty())bid[rt]=0;
		else bid[rt]=b[x].begin()->second;
		if(r[x].empty())rid[rt]=0;
		else rid[rt]=r[x].rbegin()->second;
		return;
	}
	pushdown(rt);
	ll mid=(l+rr)/2;
	if(x<=mid){
		rf(rt*2,l,mid,x);
	}
	else{
		rf(rt*2+1,mid+1,rr,x);
	}
	pushup(rt);
}
ll fz(ll rt,ll l,ll r,ll L){
	if(r<L || a[rt]>0)return -1;
	if(l==r)return l;
	pushdown(rt);
	ll mid=(l+r)/2;
	ll res=fz(rt*2,l,mid,L);
	if(res!=-1)return res;
	return fz(rt*2+1,mid+1,r,L);
}
ll lz(ll rt,ll l,ll r,ll L){
	if(r<L || a[rt]>0)return -1;
	if(l==r)return l;
	pushdown(rt);
	ll mid=(l+r)/2;
	ll res=lz(rt*2+1,mid+1,r,L);
	if(res!=-1)return res;
	return lz(rt*2,l,mid,L);
}
ll queryb(ll rt,ll l,ll r,ll x){
	if(r<=x)return bid[rt];
	ll mid=(l+r)/2;
	if(x<=mid)return queryb(rt*2,l,mid,x);
	return getmin(bid[rt*2],queryb(rt*2+1,mid+1,r,x));
}
ll queryr(ll rt,ll l,ll r,ll x){
	if(l>=x)return rid[rt];
	ll mid=(l+r)/2;
	if(x>mid)return queryr(rt*2+1,mid+1,r,x);
	return getmax(rid[rt*2+1],queryr(rt*2,l,mid,x));
}
void putb(ll id){
	ll x=d[id].pos;
	b[x].insert({d[id].t,id});
	in[id]=1;
	update(1,0,n,x,n,-1);
	rf(1,0,n,x);
}
void delb(ll id){
	ll x=d[id].pos;
	b[x].erase({d[id].t,id});
	in[id]=0;
	update(1,0,n,x,n,1);
	rf(1,0,n,x);
}
void putr(ll id){
	ll x=d[id].pos;
	r[x].insert({d[id].t,id});
	in[id]=0;
	rf(1,0,n,x);
}
void delr(ll id){
	ll x=d[id].pos;
	r[x].erase({d[id].t,id});
	rf(1,0,n,x);
}
void ins(ll id){
	ll x=d[id].pos;;
	ll p=fz(1,0,n,x);
	if(p==-1){
		putb(id);
		return;
	}
	ll j=queryb(1,0,n,p);
	if(j && d[id].t>d[j].t){
		delb(j);
		putr(j);
		putb(id);
	}else{
		putr(id);
	}
}
void del(ll id){
	if(!in[id]){
		delr(id);
		return;
	}
	delb(id);
	ll p=lz(1,0,n,0);
	if(p==n)return  ;
	ll j=queryr(1,0,n,p+1);
	if(j){
		delr(j);
		putb(j);
	}
}
void write(){
	ll p=rid[1];
	if(!p)cout<<0<<'\n';
	else if(d[p].t==inf)cout<<-1<<'\n';
	else cout<<d[p].t<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>q;
	for(ll i=1;i<=n;i++){
		d[i].id=i;
		cin>>d[i].c>>d[i].t;
		d[i].pos=max(0ll,n-d[i].c);
		if(d[i].t==-1)d[i].t=inf;
	}
	build(1,0,n);
	for(ll i=1;i<=n;i++){
		ins(i);//写个题一直有蚊子在叮我。。。 
	}
	write();
	while(q--){
		ll idn,cn,tn;
		cin>>idn>>cn>>tn;
		del(idn);
		d[idn].c=cn;
		if(tn==-1){
			d[idn].t=inf;
		}else d[idn].t=tn;
		d[idn].pos=max(0ll,n-cn);
		ins(idn);
		write();
	}
	return 0;
}