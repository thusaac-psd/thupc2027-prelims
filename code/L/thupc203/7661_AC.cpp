#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod=1e9+7;
ll power(ll a,ll p){
    ll res=1;
    while(p){
        if(p&1)res=res*a%mod;
        p>>=1;
        a=a*a%mod;
    }
    return res;
}
int n,k;
vector<int> edge[2005];
int a[2005];
ll inv[2005];
int dep[2005];
namespace S0{
    ll ans;
    void dfs(int x,int f,int s,ll now){
        if(f&&a[x]==a[s]+dep[x])ans=(ans+now)%mod,now=now*2%mod;
        for(int y:edge[x])if(y!=f)dep[y]=dep[x]+1,dfs(y,x,s,now);
    }
    ll solve0(){
        ans=n;
        for(int i=1;i<=n;i++){
            dep[i]=0;
            dfs(i,0,i,1);
        }
        return ans;
    }
}
namespace S1{
    ll ans;
    void dfs(int x,int f,int s,ll now){
        if(f&&x>s&&abs(a[x]-a[s])==dep[x]+k)ans++;
        for(int y:edge[x])if(y!=f)dep[y]=dep[x]+1,dfs(y,x,s,now);
    }
    ll solve1(){
        ans=n;
        for(int i=1;i<=n;i++){
            dep[i]=0;
            dfs(i,0,i,1);
        }
        return ans;
    }
}
int st[2005],top;
int sum[2005],sum1[2005];
ll ans;
void dfs(int x,int f){
    for(int y:edge[x])if(y!=f)dep[y]=dep[x]+1,dfs(y,x);
}
void dfs1(int x,int f,int s){
    st[++top]=x;
    if(a[x]>a[s]||a[x]==a[s]&&x>s)if(top>-(k/2)&&a[x]==a[s]+dep[x]+k){
        // printf("s=%d x=%d %d\n",s,x,st[top+(k/2)+1]);
        sum[st[top+(k/2)]]++;
        sum1[st[top+(k/2)+1]]++;
    }
    for(int y:edge[x])if(y!=f)dep[y]=dep[x]+1,dfs1(y,x,s);
    top--;
}
void dfs(int x,int f,int s,ll now){
    ll mul=1;
    for(int y:edge[x])if(y!=f)mul=mul*(sum1[y]+1)%mod;
    // printf("s=%d x=%d ans+=%lld\n",s,x,now*(mul-1));
    ans=(ans+now*(mul-1))%mod;
    for(int y:edge[x])if(y!=f)dfs(y,x,s,now*mul%mod*inv[sum1[y]+1]%mod);
}
void solve(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++)inv[i]=power(i,mod-2);
    for(int i=1;i<=n;i++)edge[i].clear();
    for(int i=1;i<n;i++){
        int x,y;scanf("%d%d",&x,&y);
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    for(int i=1;i<=n;i++)scanf("%d",&a[i]);
    if(!k)return printf("%lld\n",S0::solve0()),void();
    if(k>0||k%2)return printf("%lld\n",S1::solve1()),void();
    ans=n;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)sum[j]=sum1[j]=0;
        dep[i]=0;
        dfs1(i,0,i);
        dfs(i,0,i,1);
    }
    printf("%lld\n",ans);
}
int main(){
    int _;scanf("%d",&_);
    while(_--)solve();
    return 0;
}