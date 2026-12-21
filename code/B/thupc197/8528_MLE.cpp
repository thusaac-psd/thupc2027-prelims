#include <bits/stdc++.h>
#include <bits/extc++.h>
#define ll long long
#define mod0 1000000009
#define mod1 998244353
#define N 150010
#define M 15000010
// #define gp_hash_table unordered_map
using namespace std;
using namespace __gnu_pbds;
const int B0=114511;
const int B1=19260817;
int n,cnt,lst[N],num[M],st[M],to[M],pw0[M],pw1[M];
bool vis[N];
string s[N];
vector<int> pre[N],suf[N];
gp_hash_table<ll,int> mp;
int solve(){
    memset(num,0,sizeof(num));
    cnt=0;
    mp.clear();
    for(int i=0;i<n;i++){
        pre[i].clear();
        suf[i].clear();
        for(int j=0,v0=0,v1=0;j<s[i].size();j++){
            v0=(1ll*v0*B0+s[i][j]+123)%mod0;
            v1=(1ll*v1*B1+s[i][j]+987)%mod1;
            ll v=1ll*v0*mod1+v1;
            if(mp.find(v)==mp.end()) mp[v]=cnt++;
            pre[i].push_back(mp[v]);
        }
        int sz=s[i].size();
        lst[i]=sz,vis[i]=false;
        for(int j=sz-1,v0=0,v1=0;j>=0;j--){
            v0=(1ll*v0+1ll*(s[i][j]+123)*pw0[sz-j-1])%mod0;
            v1=(1ll*v1+1ll*(s[i][j]+987)*pw1[sz-j-1])%mod1;
            ll v=1ll*v0*mod1+v1;
            if(mp.find(v)!=mp.end()){
                suf[i].push_back(mp[v]);
                num[suf[i].back()]++;
            }
        }
    }
    for(int i=0;i<cnt;i++) st[i+1]=st[i]+num[i];
    for(int i=0;i<n;i++) for(auto &x:suf[i]) to[st[x]++]=i;
    for(int i=cnt;i;i--) st[i]=st[i-1];
    st[0]=0;
    vis[0]=true;
    vector<int> cur;
    cur.push_back(0);
    for(int L=s[0].size();L;L--){
        for(int _=0;_<cur.size();_++){
            int i=cur[_];
            while(lst[i]>=L){
                int x=pre[i][--lst[i]],l=st[x],r=st[x+1];
                for(int j=l;j<r;j++) if(!vis[to[j]]){
                    vis[to[j]]=true;
                    cur.push_back(to[j]);
                }
            }
        }
        if(cur.size()>=n) return L;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    pw0[0]=pw1[0]=1;
    for(int i=1;i<M;i++){
        pw0[i]=(1ll*pw0[i-1]*B0)%mod0;
        pw1[i]=(1ll*pw1[i-1]*B1)%mod1;
    }
    cin>>n;
    for(int i=0;i<n;i++) cin>>s[i];
    int ans=solve();
    for(int i=0;i<n;i++) reverse(s[i].begin(),s[i].end());
    ans=min(ans,solve());
    cout<<ans<<'\n';
    return 0;
}