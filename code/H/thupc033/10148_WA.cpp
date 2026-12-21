#include<bits/stdc++.h>
using namespace std;
#define int long long
int t;
int a,b[2000005];
struct m{
    int v,next;
}edge[4000005];
int head[2000005],cnt;
void add(int x,int y){
    edge[++cnt]={y,head[x]};
    head[x]=cnt;
}
int mitag[2000005],mxtag[2000005];
int crmi[2000005],ctmi,crmx[2000005],ctmx;
int ans;
void dfs(int x,int f){
    for(int i=head[x];i;i=edge[i].next){
        int v=edge[i].v;
        if(v==f)continue;
        dfs(v,x);
    }
    ctmi=0;
    ctmx=0;
    for(int i=head[x];i;i=edge[i].next){
        int v=edge[i].v;
        if(v==f)continue;
        if(mitag[v])crmi[++ctmi]=mitag[v];
        if(mxtag[v])crmx[++ctmx]=mxtag[v];
    }
    sort(crmi+1,crmi+ctmi+1);
    sort(crmx+1,crmx+ctmx+1);
    if(ctmi)mitag[x]=crmi[ctmi-1];
    if(ctmi)crmi[ctmi]-=crmi[ctmi-1];
    if(ctmx)mxtag[x]=crmx[ctmx-1];
    if(ctmx)crmx[ctmx]-=crmx[ctmx-1];
    b[x]-=mitag[x];
    b[x]+=mxtag[x];
    int qwq=b[x];
    if(b[x]<=0){
        b[x]=-b[x];
        // ans+=crmi[ctmi];
        if(crmx[ctmx]>=b[x]){
            mxtag[x]+=b[x];
            // ans+=crmx[ctmx]-b[x];
            int rem=crmx[ctmx]-b[x];
            if(crmi[ctmi]>rem){
                ans+=crmi[ctmi]-rem;
            }
        }else{
            mxtag[x]+=b[x];
            ans+=crmi[ctmi];
            // ans+=b[x]-crmx[ctmx];
        }
    }
	if(qwq>=0){
        if(crmi[ctmi]>=b[x]){
            mitag[x]+=b[x];
            // ans+=crmi[ctmi]-b[x];
            int rem=crmi[ctmi]-b[x];
            if(crmx[ctmx]>rem){
                ans+=crmx[ctmx]-rem;
            }
        }else{
            ans+=crmx[ctmx];
            mitag[x]+=b[x];
            // ans+=b[x]-crmi[ctmi];
        }
    }
    if(x==1){
        ans+=mitag[x];
        ans+=mxtag[x];
    }
    // printf("%lld %lld %lld\n",ans,mitag[x],mxtag[x]);
}
signed main(){
    scanf("%lld",&t);
    while(t--){
        scanf("%lld",&a);
        for(int i=1;i<=a;i++){
            mitag[i]=0;
            mxtag[i]=0;
            scanf("%lld",&b[i]);
            head[i]=0;
        }
        cnt=0;
        for(int i=1;i<a;i++){
            int l,r;
            scanf("%lld %lld",&l,&r);
            add(l,r);
            add(r,l);
        }
        ans=0;
        dfs(1,0);
        printf("%lld\n",ans);
    }
}