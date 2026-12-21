#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using P=pair<ll,int>;
const int M=1<<17;
const ll inf=2e18,inf2=4e18;
struct node{
    int sm,pr;P mi,mr;
}tr[M*2];
inline node mrg(const node &a,const node &b){
    return {a.sm+b.sm,min(a.pr,a.sm+b.pr),min(a.mi,b.mi),max(a.mr,b.mr)};
}
int n,q,d[100005];ll w[100005];bool ini[100005];
set<P> si[100005],sr[100005];
inline void upd(int p){
    int u=M+p,v=(p>0)-(int)si[p].size();
    tr[u]={v,v,si[p].empty()?P{inf2,-1}:*si[p].begin(),sr[p].empty()?P{-1,-1}:*sr[p].rbegin()};
    for(u>>=1;u>0;u>>=1) tr[u]=mrg(tr[u<<1],tr[u<<1|1]);
}
int first0(int ql,int u=1,int l=0,int r=M-1,int pf=0){
    if(r<ql||pf+tr[u].pr>0) return -1;
    if(l==r) return l;
    int m=(l+r)>>1,res=first0(ql,u<<1,l,m,pf);
    return res!=-1?res:first0(ql,u<<1|1,m+1,r,pf+tr[u<<1].sm);
}
inline int last0(){
    int u=1,pf=0;
    while(u<M)
        if(pf+tr[u<<1].sm+tr[u<<1|1].pr==0){pf+=tr[u<<1].sm;u=u<<1|1;}
        else u<<=1;
    return u-M;
}
inline P qryI(int r){
    P res={inf2,-1};
    for(int R=M+r+1;R>1;R>>=1) if(R&1) res=min(res,tr[--R].mi);
    return res;
}
inline P qryR(int l){
    P res={-1,-1};
    for(int L=M+l,R=M*2;L<R;L>>=1,R>>=1) if(L&1) res=max(res,tr[L++].mr);
    return res;
}
inline void mod(int i,bool isI,bool add){
    set<P> &s=(isI?si:sr)[d[i]];ini[i]=isI&&add;
    if(add) s.insert({w[i],i});
    else s.erase({w[i],i});
    upd(d[i]);
}
inline void ins(int i){
    int L=first0(d[i]);
    if(L==-1){
        mod(i,1,1);
        return;
    }
    P f=qryI(L);
    if(f<P{w[i],i}){
        mod(f.second,1,0);
        mod(i,1,1);
        mod(f.second,0,1);
    }
    else mod(i,0,1);
}
inline void del(int i){
    if(!ini[i]){
        mod(i,0,0);
        return;
    }
    mod(i,1,0);
    P g=qryR(last0()+1);
    if(g.second!=-1){
        mod(g.second,0,0);
        mod(g.second,1,1);
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cin>>n>>q;
    for(int i=0;i<M;i++) tr[M+i]={i>0,i>0,{inf2,-1},{-1,-1}};
    for(int i=M-1;i>0;i--) tr[i]=mrg(tr[i<<1],tr[i<<1|1]);
    for(int i=1;i<=n;i++){
        ll c,t;cin>>c>>t;
        d[i]=c>=n?0:(int)(n-c);
        w[i]=t<0?inf:t;
        ins(i);
    }
    ll a=tr[1].mr.first;cout<<(a==inf?-1:max(0LL,a))<<endl;
    while(q--)
    {
        int id;ll c,t;cin>>id>>c>>t;
        del(id);d[id]=c>=n?0:(int)(n-c);w[id]=t<0?inf:t;ins(id);
        a=tr[1].mr.first;cout<<(a==inf?-1:max(0LL,a))<<endl;
    }
    return 0;
}