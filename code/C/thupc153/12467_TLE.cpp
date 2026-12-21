/*
    Author: YZB
    Problem:
    Status:
*/
#include <bits/stdc++.h>
#define int long long
#define ll long long
//#define FILE
using namespace std;
const int N=2e5+5;
const ll inf=1e18;
int n,Q,tot,rt[N];
ll bk[N];
struct node{
	int ct,lc,rc,mx;
};
struct Tree{
	int ct[N<<6],lc[N<<6],rc[N<<6],tot,mx[N<<6];
	int stk[N<<6],top;
	node bin[N<<6];
	void clr(){
		for(int i=1;i<=tot;i++)lc[i]=rc[i]=ct[i]=mx[i]=0;
		tot=0;
	}
	void up(int p){
		ct[p]=ct[lc[p]]+ct[rc[p]];
		mx[p]=max(mx[lc[p]],mx[rc[p]]-ct[lc[p]]);
//		cout<<"#"<<p<<' '<<ct[p]<<' '<<mx[p]<<' '<<mx[lc[p]]<<' '<<mx[rc[p]]<<' '<<ct[lc[p]]<<'\n';
	}
	void psh(int p){
		bin[++top]={ct[p],lc[p],rc[p],mx[p]};
		stk[top]=p;
	}
	void ins(int &q,int l,int r,int x,int y){
		int p=++tot;
		ct[p]=ct[q],lc[p]=lc[q],rc[p]=rc[q],mx[p]=mx[q];
		if(l==r){
			ct[p]+=y,mx[p]=l;
			return q=p,void();
		}
		int mid=l+r>>1;
		if(x<=mid)ins(lc[p],l,mid,x,y);
		else ins(rc[p],mid+1,r,x,y);
		q=p,up(p);
	}
	void ins2(int &p,int l,int r,int x,int y){
		if(!p)p=++tot;
		psh(p);
		if(l==r){
			ct[p]+=y;
			mx[p]=ct[p]?l:0;
			return ;
		}
		int mid=l+r>>1;
		if(x<=mid)ins2(lc[p],l,mid,x,y);	
		else ins2(rc[p],mid+1,r,x,y);
		up(p);
	}
	void rl(int tt){
		tot=tt;
		while(top){
			int p=stk[top];
			ct[p]=bin[top].ct,lc[p]=bin[top].lc,rc[p]=bin[top].rc;
			mx[p]=bin[top].mx,top--;
		}
	}
}T;
ll ct[N];
ll tim[N];
array<ll,3> Qr[N];
vector<int> vq[N];
void build(){
	for(int i=1;i<=tot;i++)vq[i].clear(),rt[i]=0;
	T.clr();
	for(int i=1;i<=n;i++)vq[tim[i]].push_back(i);
	for(int i=tot;i;i--){
		rt[i]=rt[i+1];
		for(int x:vq[i])T.ins(rt[i],0,n+1,ct[x],1);
	}
//	cout<<T.mx[rt[2]]<<' '<<T.ct[rt[2]]<<'\n'; 
}
int tp,op[N],st[N],sc[N];
bool chk(int mid){
	int t=rt[mid+1];
	int nw=T.tot;
	for(int i=1;i<=tp;i++)if(st[i]>mid)T.ins2(t,0,n+1,sc[i],op[i]);
//	cout<<"#"<<bk[mid]<<' '<<T.mx[t]<<' '<<T.ct[t]<<'\n';
	bool rs=T.mx[t]<=n-T.ct[t];
	T.rl(nw);
	return rs;
}
signed main(){
#ifdef FILE
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>n>>Q;
    for(int i=1;i<=n;i++){
    	ll cc;
    	cin>>cc>>tim[i];
    	cc=min(cc,(ll)n+1);
		ct[i]=cc,bk[++tot]=tim[i]; 
	}
	for(int i=1;i<=Q;i++)cin>>Qr[i][0]>>Qr[i][1]>>Qr[i][2],bk[++tot]=Qr[i][2];
	for(int i=1;i<=tot;i++)if(bk[i]==-1)bk[i]=inf+1;
	bk[++tot]=0;
	bk[++tot]=inf+1;
	sort(bk+1,bk+tot+1);
	tot=unique(bk+1,bk+tot+1)-&bk[1];
	for(int i=1;i<=n;i++){
		if(tim[i]==-1)tim[i]=inf+1;
		tim[i]=lower_bound(bk+1,bk+tot+1,tim[i])-bk;
	}
	build();
	int L=1,R=tot-1,mid,res=tot;
	while(L<=R){
		mid=L+R>>1;
		if(chk(mid))res=mid,R=mid-1;
		else L=mid+1;
	}
	if(res==tot)cout<<"-1\n";
	else cout<<bk[res]<<'\n';
	for(int _=1;_<=Q;_++){
		auto [id,cc,tt]=Qr[_];
		cc=min(cc,(ll)n+1);
		if(tt==-1)tt=inf+1;
		tt=lower_bound(bk+1,bk+tot+1,tt)-bk;
		op[++tp]=1,st[tp]=tt,sc[tp]=cc;
		op[++tp]=-1,st[tp]=tim[id],sc[tp]=ct[id];
		L=1,R=tot-1,res=tot;
		while(L<=R){
			mid=L+R>>1;
			if(chk(mid))res=mid,R=mid-1;
			else L=mid+1;
		}
		if(res==tot)cout<<"-1\n";
		else cout<<bk[res]<<'\n';
		ct[id]=cc,tim[id]=tt; 
		if(tp==650)
		tp=0,build();
	}
    return 0;
}
/*
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
*/
