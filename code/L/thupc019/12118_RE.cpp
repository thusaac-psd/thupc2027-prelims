#include<bits/stdc++.h>
#define N 50005
#define pa pair<int,int>
#define ll long long
#define fi first
#define se second
#define u128 __int128
using namespace std;
const ll mod=1e9+7;
ll fff[N],*dp[N],*s[N],*now;
int tot=0;
int mx[N],si[N],d[N],son[N],id[N];
ll a[N];vector<int>v[N];
void dfs(int x,int y){
    mx[x]=1;son[x]=0;
    for(auto vv:v[x])if(vv!=y){
        dfs(vv,x);
        if(mx[vv]>mx[son[x]])son[x]=vv;
        mx[x]=max(mx[x],mx[vv]+1);
    }
}struct node{
    int x,id;
}e[N];
bool cmp(node x,node y){
    return x.x>y.x;
}ll ans=0;int rt=0,n;
ll inv[N],g[N],k;
ll qpow(ll x,ll y){
    ll sum=1;
    while(y){
        if(y&1)sum=sum*x%mod;
        x=x*x%mod;y>>=1;
    }return sum;
}void dfs2(int x,int y){
    if(son[y]!=x){
        dp[x]=now;now+=mx[x]+1;
        s[x]=now;now+=mx[x]+1;
        tot+=mx[x]*2+1*2;
    }else{
        dp[x]=dp[y]+1;
        s[x]=s[y]+1;
    }vector<node>o;
    if(x!=rt)d[x]=d[y]+1;
    else d[x]=0;g[x]=0;
    for(auto vv:v[x])if(vv!=y){
        dfs2(vv,x);g[x]+=g[vv];g[x]%=mod;
    }
    ll to=-1,ok=0;
    if(k%2==0){
        ll u=(2*d[x]+k+2*a[rt])/2,sum=1,ff=0;
        to=u-(a[rt]+d[x]+k);//cout<<rt<<" "<<x<<" "<<to<<endl;
        for(auto vv:v[x])if(vv!=y){
            if(0<to&&to<=mx[vv])(sum*=(1+dp[vv][to-1]))%=mod,ok++;
        }for(auto vv:v[x])if(vv!=y){
            if ((1 + dp[vv][to - 1]) % mod == 0) while (1);
            if(0<to&&to<=mx[vv])ff+=(sum*qpow(1+dp[vv][to-1],mod-2)%mod-1)%mod*(s[vv][to]+mod)%mod;
        }sum--;//cout<<sum<<endl;
        g[x]%=mod;
        if(ok>=2){//cout<<1<<endl;
            ll ad=sum-dp[x][to]+mod,ad2=ad+ff%mod;
            for(auto vv:v[x])if(0<to&&to<=mx[vv]&&vv!=son[x])ad2-=dp[vv][to-1];ad2%=mod;
            ad2 = (ad2 + mod) % mod;
            (dp[x][to]+=ad)%=mod;
            for(int i=1;i<=to;i++)(s[x][i]+=ad2)%=mod;
        }
    }
    for(auto vv:v[x])if(vv!=y&&vv!=son[x]){
        for(int i=0;i<mx[vv];i++)(s[x][i+1]+=s[vv][i])%=mod;
        for(int i=0;i<mx[vv];i++)if(i!=to-1)(dp[x][i+1]+=dp[vv][i])%=mod;
    }
    if(son[x])s[x][0]+=s[x][1];s[x][0]%=mod;
    if(d[x]==a[x]-a[rt]-k&&(a[x]>a[rt]||(a[x]==a[rt]&&x>rt))){
        dp[x][0]=1;//ans++;
        g[x]*=2;g[x]%=mod;
        if(to==0)g[x]+=s[x][1];g[x]%=mod;
        s[x][0]++;
    }if(x==rt)ans+=s[x][1]+1;
    if(rt==1){
        //cout<<x<<" "<<s[x][0]<<endl;
    }
}void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)v[i].clear();
    for(int i=1;i<n;i++){
        int a,b;
        cin>>a>>b;
        v[a].push_back(b);
        v[b].push_back(a);
    }for(int i=1;i<=n;i++){
        cin>>a[i];
    }ans=0;
    for(int i=1;i<=n;i++){
        for(int j=0;j<=tot;j++)fff[j]=0;
        now=fff;
        tot=0;rt=i;
        dfs(rt,0);dfs2(rt,0);ans%=mod;ans+=g[rt];ans%=mod;
    }
    cout<<(ans%mod+mod)%mod<<"\n";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    inv[0]=1;
    for(int i=1;i<N;i++)inv[i]=qpow(i,mod-2);
    int t=1;
    cin>>t;
    while(t--)solve();
    return 0;
}/*
1
10 -2
1 2
2 3
3 4
2 5
2 6
3 7
4 8
6 9
5 10
-4 -1 -1 -3 2 3 1 0 3 5
*/