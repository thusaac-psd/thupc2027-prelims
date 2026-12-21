#include<bits/stdc++.h>
#define onlin
#define ll long long
#define ull unsigned long long
#define endl '\n'
using namespace std;
int n;
vector<int> tu[2000005];
ll a[2000005],ans;
inline ll dfs(int idx,int fa){
ll res=llabs(a[idx]);
ans=max(ans,2*res);
for(int v:tu[idx]){
if(v==fa) continue;
        ll val=llabs(a[v]-a[idx])+dfs(v,idx);
                ans=max(ans,val+res);
                        res=max(res,val);
                        }return res;
                        }
                        inline void solve(){
                        cin>>n;
                        for(int i=1;i<=n;i++) cin>>a[i];
                        for(int i=1;i<n;i++){
                        int u,v;cin>>u>>v;tu[u].push_back(v),tu[v].push_back(u);
                        }
                        ans=0;dfs(1,0);
                        cout<<ans/2<<endl;
                        for(int i=1;i<=n;i++) a[i]=0,tu[i].clear();
                        }
                        int main(){
                        #ifdef online
                        freopen(".in","r",stdin);
                        freopen(".out","w",stdout);
                        #endif
                        ios::sync_with_stdio(0);cin.tie(0);
                        int T;cin>>T;
                        while(T--) solve();

                        return 0;
                        }
                        