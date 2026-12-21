#include<bits/stdc++.h>
#define int long long
#define mod 1000000007
#define FSIZ 407693
#define add(a,b) (a+=(b),a>=mod?a-=mod:0)
using namespace std;
int n,k;
int fac[FSIZ],ifac[FSIZ],inv[FSIZ];
int a[2054],rf[2054],ced[2054],ast[2054];
vector<int> l[2054];
inline int qpow(int n1,int n2){
    int n3=n1,n4=1;
    while(n2){
        if(n2&1)n4*=n3,n4%=mod;
        n3*=n3,n3%=mod;n2>>=1;
    }return n4;
}
void dfs1(int rt,int pat,int now,int fa,int dep){
    if(dep==(-k)/2)pat=rt;
    // printf("%lld %lld %lld %lld %lld\n",now,a[now],rt,a[rt],-dep+k);
    if(a[now]<a[rt]||(a[now]==a[rt]&&now<rt)){
        if(a[now]==a[rt]-dep-k){
            if(pat)rf[ced[pat]]++;
        }
    }
    for(auto to:l[now]){
        ced[now]=to;
        if(to!=fa)dfs1(rt,pat?ced[pat]:0,to,now,dep+1);
    }
}
int ans=0;
void dfs2(int rt,int now,int fa,int cur,int dep){
    int sum1=1;
    // printf("!%lld %lld %lld %lld %lld\n",rt,now,fa,cur,dep);
    for(auto to:l[now]){
        sum1=sum1*(rf[to]+1)%mod;
        // printf("*%lld %lld %lld\n",rt,to,rf[to]);
    }
    if(dep>=(-k)/2)add(ans,(sum1-1)*cur%mod);
    if(a[now]<a[rt]||(a[now]==a[rt]&&now<rt)){
        if(a[now]==a[rt]-dep-k){
            if(dep>(-k)/2)add(ans,ast[dep-(-k)/2-1]);
        }
    }
    for(auto to:l[now]){
        if(to!=fa){
            int cn=cur;
            if(dep>=(-k)/2){
                cur=cur*sum1%mod*inv[rf[to]+1]%mod;
                ast[dep]=cur;
            }
            else ast[dep]=0;
            dfs2(rt,to,now,cur,dep+1);
        }
    }
}
void dfs3(int rt,int now,int fa,int cur,int dep){
    if(a[now]<a[rt]||(a[now]==a[rt]&&now<rt)){
        if(a[now]==a[rt]-dep-k){
            add(ans,cur);
            cur=cur*2%mod;
        }
    }
    for(auto to:l[now]){
        if(to!=fa){
            dfs3(rt,to,now,cur,dep+1);
        }
    }
}
void dfs4(int rt,int now,int fa,int dep){
    if(a[now]<a[rt]||(a[now]==a[rt]&&now<rt)){
        if(a[now]==a[rt]-dep-k){
            add(ans,1);
        }
    }
    for(auto to:l[now]){
        if(to!=fa){
            dfs4(rt,to,now,dep+1);
        }
    }
}
signed main(){
    fac[0]=1;for(int i=1;i<=FSIZ-1;i++)fac[i]=fac[i-1]*i%mod;
    ifac[FSIZ-1]=qpow(fac[FSIZ-1],mod-2);for(int i=FSIZ-1;i>=1;i--)ifac[i-1]=ifac[i]*i%mod;
    inv[0]=0;for(int i=1;i<=FSIZ-1;i++)inv[i]=ifac[i]*fac[i-1]%mod;
    int t;
    scanf("%lld",&t);
    while(t--){
        scanf("%lld%lld",&n,&k);
        for(int i=1;i<=n;i++)l[i].clear();
        for(int i=1;i<n;i++){
            int in1,in2;scanf("%lld%lld",&in1,&in2);
            l[in1].push_back(in2);l[in2].push_back(in1);
        }
        for(int i=1;i<=n;i++)scanf("%lld",a+i);
        ans=n;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)rf[j]=ced[j]=ast[j]=0;
            if(k<0&&((-k)%2==0)){
                dfs1(i,0,i,0,0);
                dfs2(i,i,0,1,0);
            }
            else if(k==0){
                dfs3(i,i,0,1,0);
            }
            else{
                dfs4(i,i,0,0);
            }
            // printf("~%lld\n",ans);
        }
        printf("%lld\n",ans);
    }
}