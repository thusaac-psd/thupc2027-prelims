#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+10;
const int p=1e9+7;
int n,k,a[N],rt,ans,pw[N];
vector<int> g[N];
int dis[N][N];
void dfs(int y,int x,int fa){
    for(int v:g[x]){
        if(v==fa) continue;
        dis[y][v]=dis[y][x]+1;
        dfs(y,v,x);
    }
}
void dfs1(int x,int fa,int cnt,int lq){
    if(x!=rt&&lq==a[x]){
        ans=(ans+pw[cnt]-1)%p;
        cnt++;
    }
    for(int v:g[x]){
        if(v==fa) continue;
        dfs1(v,x,cnt,lq+1);
    }
}
unordered_map<int,int> cnt,c1,kong;
unordered_map<int,int> t0,t1;
//t0 : a+d;t1 : a-d
int dep[N],pre[N];
vector<int> qry;
void dfs2(int x,int fa)
{
    // cerr<<"! "<<x<<" "<<dep[x]<<"\n";
    if(dep[x]==k/2)
    {
        pre[x]=x;
        cnt[a[x]]++;
        qry.push_back(a[x]);
    }
    if(dep[x]>k/2)
    {
        // cerr<<x<<" "<<pre[x]<<" "<<dep[x]+k/2-k<<" "<<abs(a[x]-a[pre[x]])<<"\n";
        if((abs(a[x]-a[pre[x]]))==dep[x]+k/2-k)
        {
            c1[a[pre[x]]]++;
        }
        t0[a[x]+dep[x]]++,t1[a[x]-dep[x]]++;
    }
    for(int i:g[x])
    {
        if(i==fa) continue;
        dep[i]=dep[x]+1;
        if(dep[x]>=k/2) pre[i]=pre[x];
        dfs2(i,x);
    }
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    pw[0]=1;
    for(int i=1;i<=n;i++) pw[i]=pw[i-1]*2%p;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=n;i++) dfs(i,i,0);
    ans=n;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(dis[i][j]+k==abs(a[i]-a[j])) ans++;
        }
    }
    // cerr<<ans<<"\n";
    if(k==0){
        for(int i=1;i<=n;i++){
            rt=i;
            dfs1(i,0,0,a[i]);
        }
    }else if(k<0&&k%2==0){
        k=-k;
        for(int i=1;i<=n;i++)
        {
            //meiju i
            cnt=kong,c1=kong,t0=kong,t1=kong;
            // cerr<<" -- "<<i<<"\n";
            dep[i]=0;
            dfs2(i,i);
            //dfs2 and get col->cnt (cnt);get pre(dep=k/2)
            for(int j:qry)
            {
                // cerr<<i<<" "<<j<<" "<<cnt[j]<<"\n";
                if(cnt[j]<=1) continue;
                int Cnt=cnt[j];
                if(Cnt>=3)
                {
                    int val=(pw[Cnt]+p-1+p-Cnt+p-(Cnt*(Cnt-1)/2)%p)%p;
                    ans=(ans+val)%p;
                }
                //case with all k/2 >=2 ====== ok!
                int all=t0[j-k/2+k]+t1[j+k/2-k];
                // cerr<<i<<" "<<j<<" "<<Cnt<<" "<<all<<" "<<c1[j]<<"\n";
                int C0=all-c1[j],C1=c1[j];
                if(Cnt>=2)
                {
                    int val=(pw[Cnt]+p-1+p-Cnt)%p;
                    ans=(ans+val*C0)%p;
                    //C0
                }
                if(Cnt>=3)
                {
                    int val=(pw[Cnt-1]+p-1+p-Cnt+1)%p;
                    ans=(ans+val*C1)%p;
                    //C0
                }
                ////getc1->for a dep(y)>k/2,panding y--prey
                ////get(c0+c1) tong
                cnt[j]=0;
            }
            //case with one >k/2 -> my task is to get c0,c1
        }
    }
    cout<<ans<<"\n";
}
signed main(){
    int _;
    cin>>_;
    while(_--) solve();
    return 0;
}