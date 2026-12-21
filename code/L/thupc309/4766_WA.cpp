#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include<set>
#include<cstdlib>
#include<map>
#include<bitset>
#include<random>
#include<ctime>
#include<stdint.h>
#include<queue>
#include<cassert>
#include<climits>
#include<memory>
using namespace std;
const int mod=1000000007;
const int maxn=2005;
using ll=long long;
int T,n,k,L,p[maxn],pw2[maxn],gd[maxn],dep[maxn],Fa[maxn],jp[maxn],stk[maxn];
int g1[maxn],g2[maxn],pre[maxn];
vector<int> tree[maxn];
pair<int,int> px[maxn];
void dfs(int s,int fa){
    stk[dep[s]]=s;
    if(L>0&&dep[s]>=L-1)jp[s]=stk[dep[s]-(L-1)];
    else jp[s]=0;
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa)continue;
        dep[s_]=dep[s]+1;
        Fa[s_]=s;
        dfs(s_,s);
    }
}
int dfs_(int s,int zx){
    int res=0;
    if(gd[s]>gd[zx]&&dep[s]+k==p[s]-p[zx]){
        //printf("%d %d\n",s,zx);
        int t=jp[s];
        if(L==0)res=1;
        else if(t)res=pw2[pre[t]];
        else res=1;
    }
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==Fa[s])continue;
        int tmp=dfs_(s_,zx),xs=1;
        if(L==0)xs=pw2[g1[s]];
        else if(L>0){
            int t=Fa[jp[s]];
            if(Fa[t])xs=pw2[g1[Fa[t]]-g2[t]];
        }
        res=(res+(ll)xs*tmp)%mod;
    }
    return res;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<=n;++i)tree[i].clear();
        for(int i=1;i<n;++i){
            int u,v;cin>>u>>v;
            tree[u].push_back(v);
            tree[v].push_back(u);
        }
        pw2[0]=1;
        for(int i=1;i<=n;++i)pw2[i]=pw2[i-1]*2%mod;
        int ans=n;
        for(int i=1;i<=n;++i)cin>>p[i],px[i]=make_pair(p[i],i);
        sort(px+1,px+n+1);
        for(int i=1;i<=n;++i)gd[px[i].second]=i;
        for(int i=1;i<=n;++i){
            dep[i]=0;Fa[i]=0;
            if(k<=0&&k%2==0)L=-k/2;else L=-1;
            dfs(i,0);
            for(int j=1;j<=n;++j)g1[j]=g2[j]=pre[j]=0;
            for(int j=1;j<=n;++j)if(gd[j]>gd[i]&&L>=0&&p[j]-p[i]==dep[j]-L*2){
                //printf("%d %d %d\n",i,j,jp[j]);
                if(L==0)g1[j]++;
                else if(L>0)g2[jp[j]]++,g1[Fa[jp[j]]]++;
            }
            for(int i=1;i<=n;++i){
                int nw=0;
                for(int j=0;j<tree[i].size();++j){
                    int i_=tree[i][j];
                    if(i_==Fa[i])continue;
                    pre[i_]=nw;
                    nw+=g2[i_];
                }
            }
            ans=(ans+dfs_(i,i))%mod;
        }
        cout<<ans<<'\n';
    }
    return 0;
}