#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=3e5+5;
const ll inf=1ll*(1e18+5);
int n,qn,m,vn;
ll rawc0[maxn],rawcj[maxn];
int c0[maxn];
ll t0[maxn];
int ans[maxn],q[maxn],q1[maxn],q2[maxn];
ll val[maxn],col[maxn];
struct{int id,c; ll t;}a[maxn];
#define lc rt<<1
#define rc rt<<1|1
#define lson lc,l,mid
#define rson rc,mid+1,r
#define half (l+r)>>1

int st[maxn<<2],cs;
int cnt[maxn<<2];
ll mx[maxn<<2];

inline void tch(int rt){
    if(st[rt]!=cs){st[rt]=cs;cnt[rt]=0;mx[rt]=-inf;}
}
inline void pushup(int rt){
    tch(lc);tch(rc);
    cnt[rt]=cnt[lc]+cnt[rc];
    mx[rt]=max(mx[lc],mx[rc]-cnt[lc]);
}
void upd(int rt,int l,int r,int pos,int d,ll v){
    tch(rt);
    if(l==r){
        cnt[rt]+=d;
        mx[rt]=cnt[rt]>0?v-1:-inf;
        return;
    }
    int mid=half;
    if(pos<=mid)upd(lson,pos,d,v);
    else upd(rson,pos,d,v);
    pushup(rt);
}

int vs[maxn],pc[maxn];
ll pt[maxn];

int oid[maxn],sc0[maxn];
ll st0[maxn],sv0[maxn];

void solve(int l,int r,int ql,int qr){
    if(ql>qr)return;
    if(l==r){
        for(int i=ql;i<=qr;i++)ans[q[i]]=l;
        return;
    }
    int mid=half;
    ll x=val[mid];
    ++cs;
    tch(1);
    for(int i=1;i<=n&&st0[i]>x;i++)
        upd(1,1,m,sc0[i],1,sv0[i]);
    int p=ql,c1=0,c2=0;
    int maxj=q[qr];
    int nid=cs;
    while(p<=qr&&q[p]==0){
        bool ok=(cnt[1]==0)||(mx[1]+cnt[1]<=n-1);
        if(ok)q1[++c1]=q[p];
        else q2[++c2]=q[p];
        p++;
    }
    for(int j=1;j<=maxj;j++){
        int id=a[j].id,oc;
        ll ot;
        if(vs[id]==nid){oc=pc[id];ot=pt[id];}
        else{oc=c0[id];ot=t0[id];}
        if(ot>x)upd(1,1,m,oc,-1,col[oc]);
        pc[id]=a[j].c;pt[id]=a[j].t;vs[id]=nid;
        if(pt[id]>x)upd(1,1,m,pc[id],1,col[pc[id]]);
        while(p<=qr&&q[p]==j){
            bool ok=(cnt[1]==0)||(mx[1]+cnt[1]<=n-1);
            if(ok)q1[++c1]=q[p];
            else q2[++c2]=q[p];
            p++;
        }
    }
    int i=1,j=1,k=ql;
    while(i<=c1&&j<=c2){
        if(q1[i]<=q2[j])q[k++]=q1[i++];
        else q[k++]=q2[j++];
    }
    while(i<=c1)q[k++]=q1[i++];
    while(j<=c2)q[k++]=q2[j++];
    solve(l,mid,ql,ql+c1-1);
    solve(mid+1,r,ql+c1,qr);
}

inline ll read(){
    ll x=0,f=1;char c=getchar();
    while(!isdigit(c)&&c!='-')c=getchar();
    if(c=='-'){f=-1;c=getchar();}
    while(isdigit(c)){x=x*10+c-'0';c=getchar();}
    return x*f;
}

int main(){
    n=read();qn=read();
    int cm=0,vm=0;
    for(int i=1;i<=n;i++){
        rawc0[i]=read();t0[i]=read();
        col[++cm]=rawc0[i];
        if(t0[i]>=0)val[++vm]=t0[i];
    }
    for(int j=1;j<=qn;j++){
        a[j].id=read();rawcj[j]=read();a[j].t=read();
        col[++cm]=rawcj[j];
        if(a[j].t>=0)val[++vm]=a[j].t;
    }
    sort(col+1,col+cm+1);m=unique(col+1,col+cm+1)-col-1;
    for(int i=1;i<=n;i++)c0[i]=lower_bound(col+1,col+m+1,rawc0[i])-col;
    for(int j=1;j<=qn;j++)a[j].c=lower_bound(col+1,col+m+1,rawcj[j])-col;
    val[++vm]=0;
    sort(val+1,val+vm+1);vn=unique(val+1,val+vm+1)-val-1;
    for(int i=1;i<=n;i++)if(t0[i]==-1)t0[i]=inf;
    for(int j=1;j<=qn;j++)if(a[j].t==-1)a[j].t=inf;
    for(int i=1;i<=n;i++)oid[i]=i;
    sort(oid+1,oid+n+1,[](int x,int y){return t0[x]>t0[y];});
    for(int i=1;i<=n;i++){
        int id=oid[i];
        sc0[i]=c0[id];
        st0[i]=t0[id];
        sv0[i]=col[c0[id]];
    }
    for(int i=0;i<=qn;i++)q[i+1]=i;
    solve(1,vn+1,1,qn+1);
    for(int j=0;j<=qn;j++){
        if(ans[j]==vn+1)printf("-1\n");
        else printf("%lld\n",val[ans[j]]);
    }
    return 0;
}