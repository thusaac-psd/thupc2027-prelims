#include<bits/stdc++.h>
using namespace std;
int sta[10010000],p1[10100000],p2[10010000],top;
struct SG{
    int su[301000],qm[301000];
    bool ud;
    inline void sc(int p){
        int l=(p<<1),r=(p<<1|1);
        su[p]=su[l]+su[r];
        qm[p]=min(qm[l],su[l]+qm[r]);
    }
    inline void up(int p,int l,int r,int x,int z){
        if(ud){sta[++top]=p,p1[top]=su[p],p2[top]=qm[p];}
        if(l==r){su[p]+=z;qm[p]=min(0,su[p]);return;}
        int mid=(l+r)>>1;
        if(x<=mid)up(p<<1,l,mid,x,z);
        else up(p<<1|1,mid+1,r,x,z);
        sc(p);
    }
    inline void build(int p,int l,int r){
        qm[p]=0;
        if(l==r){su[p]=(l>0);return;}
        int mid=(l+r)>>1;
        build(p<<1,l,mid),build(p<<1|1,mid+1,r);
        su[p]=su[p<<1]+su[p<<1|1];
    }
    inline void hc(){
        while(top>0){
            int p=sta[top];
            su[p]=p1[top],qm[p]=p2[top];
            top--;
        }
    }
}T;
int n,q;
#define ll long long
const ll I=1e18;
ll t[401000],c[401000];
int pr[401000],id[400100],lst[401000];
int P[400100];
const int B=1000;
ll ans[400100];
bool oc[400100];
int rk[401000],lk[401000];
int main(){
    scanf("%d%d",&n,&q);
    clock_t start = clock();
    for(int i=1;i<=n;i++){
        scanf("%lld%lld",&c[i],&t[i]),lst[i]=i;
        c[i]=min(c[i],1ll*n);
        if(t[i]==-1)t[i]=I+1;
    }
    for(int i=n+1;i<=n+q;i++){
        scanf("%d%lld%lld",&id[i],&c[i],&t[i]);
        c[i]=min(c[i],1ll*n);
        if(t[i]==-1)t[i]=I+1;
        int o=lst[id[i]];pr[o]=i-1;
        lk[i]=o;
        lst[id[i]]=i;
    }
    for(int i=1;i<=n;i++)pr[lst[i]]=n+q;
    for(int i=1;i<=n+q;i++)P[i]=i;
    sort(P+1,P+n+q+1,[&](int x,int y){return t[x]<t[y];});
    for(int i=1;i<=n+q;i++)rk[P[i]]=i;
    int lo=0;
    for(int i=min(B,n+q);;i=min(i+B,n+q)){
        T.build(1,0,n);
        T.ud=0;
        for(int j=1;j<=n;j++)if(rk[j]>i)T.up(1,0,n,n-c[j],-1);
        for(int j=n;j<=n+q;j++){
            if(j>n){
                if(rk[lk[j]]>i)T.up(1,0,n,n-c[lk[j]],1);
                if(rk[j]>i)T.up(1,0,n,n-c[j],-1);
            }
            if(!oc[j]&&T.qm[1]>=0){
                oc[j]=1;
                T.ud=1;
                ans[j]=t[P[i]];
                for(int w=i;w>lo;w--){
                    int v=P[w];
                    if(v<=j&&j<=pr[v])T.up(1,0,n,n-c[v],-1);
                    if(T.qm[1]>=0)ans[j]=t[P[w-1]];
                    else break;
                }
                T.hc();
                T.ud=0;
            }
        }
        lo=i;
        if(i==n+q)break;
    }
    for(int i=n;i<=n+q;i++)printf("%lld\n",(ans[i]>I)?(-1):ans[i]);
    return 0;
}