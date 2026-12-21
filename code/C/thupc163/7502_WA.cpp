#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=3e5+5;
const ll inf=1e18;
struct node{
    int type,id,c,t;
}q[maxn],q1[maxn],q2[maxn];
int n,qn,m,vn;
int c0[maxn],t0[maxn],c[maxn],t[maxn],ans[maxn];
ll val[maxn],col[maxn];
struct{int id,c,t;}a[maxn];
#define lc rt<<1
#define rc rt<<1|1
#define lson lc,l,mid
#define rson rc,mid+1,r
#define half (l+r)>>1
#define myself rt,l,r
int cnt[maxn<<2];
ll mx[maxn<<2];
void pushup(int rt){
    cnt[rt]=cnt[lc]+cnt[rc];
    mx[rt]=max(mx[lc],mx[rc]-cnt[lc]);
}
void build(int rt,int l,int r){
    cnt[rt]=0;mx[rt]=-inf;
    if(l==r)return;
    int mid=half;
    build(lson);build(rson);
}
void upd(int rt,int l,int r,int pos,int d,ll v){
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
void solve(int l,int r,int ql,int qr){
    if(ql>qr)return;
    if(l==r){
        for(int i=ql;i<=qr;i++)ans[q[i].id]=l;
        return;
    }
    int mid=l+r>>1;
    ll x=val[mid];
    for(int i=1;i<=n;i++)c[i]=c0[i],t[i]=t0[i];
    build(1,1,m);
    for(int i=1;i<=n;i++)
        if(t[i]==-1||t[i]>x)upd(1,1,m,c[i],1,col[c[i]]);
    int p=ql,cnt1=0,cnt2=0;
    for(int j=0;j<=qn;j++){
        if(j){
            int id=a[j].id;
            if(t[id]==-1||t[id]>x)upd(1,1,m,c[id],-1,col[c[id]]);
            c[id]=a[j].c;t[id]=a[j].t;
            if(t[id]==-1||t[id]>x)upd(1,1,m,c[id],1,col[c[id]]);
        }
        if(p<=qr&&q[p].id==j){
            bool ok=(cnt[1]==0)||(mx[1]+cnt[1]<=n-1);
            if(ok)q1[++cnt1]=q[p];
            else q2[++cnt2]=q[p];
            p++;
        }
    }
    for(int i=1;i<=cnt1;i++)q[ql+i-1]=q1[i];
    for(int i=1;i<=cnt2;i++)q[ql+cnt1+i-1]=q2[i];
    solve(l,mid,ql,ql+cnt1-1);
    solve(mid+1,r,ql+cnt1,qr);
}
int main(){
    scanf("%d%d",&n,&qn);
    int cm=0,vm=0;
    for(int i=1;i<=n;i++){
        scanf("%d%d",&c0[i],&t0[i]);
        col[++cm]=c0[i];
        if(t0[i]>=0)val[++vm]=t0[i];
    }
    for(int j=1;j<=qn;j++){
        scanf("%d%d%d",&a[j].id,&a[j].c,&a[j].t);
        col[++cm]=a[j].c;
        if(a[j].t>=0)val[++vm]=a[j].t;
    }
    sort(col+1,col+cm+1);m=unique(col+1,col+cm+1)-col-1;
    for(int i=1;i<=n;i++)c0[i]=lower_bound(col+1,col+m+1,c0[i])-col;
    for(int j=1;j<=qn;j++)a[j].c=lower_bound(col+1,col+m+1,a[j].c)-col;
    val[++vm]=0;
    sort(val+1,val+vm+1);vn=unique(val+1,val+vm+1)-val-1;
    for(int i=0;i<=qn;i++){q[i+1].id=i;q[i+1].type=0;}
    solve(1,vn+1,1,qn+1);
    for(int j=0;j<=qn;j++){
        if(ans[j]==vn+1)printf("-1\n");
        else printf("%lld\n",val[ans[j]]);
    }
    return 0;
}