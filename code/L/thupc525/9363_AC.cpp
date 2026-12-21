#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e3+5,mods=1e9+7;
int t,n,k,kk,rt,res,w[N],ut[N],up[N],v[N],qz[N],hz[N],fa[N],op,g[N],wz[N],mk[N],gs[N],dep[N],c[N],pw[N];
vector<int>p[N],jl[N],jj[N];
vector<pair<int,int> >e;
void dfs(int x){
    mk[x]=1;
    gs[dep[x]]=x;
    if(op&&k<=dep[x]&&x>rt&&v[x]-v[rt]==dep[x]+kk){
        jl[gs[dep[x]-k]].push_back(x);
        if(k)jj[gs[dep[x]-(k-1)]].push_back(x);
    }
    if(op&&k<=dep[x])up[x]=gs[dep[x]-k],ut[x]=gs[dep[x]-(k-1)];
    for(auto c:p[x]){
        if(mk[c])continue;
        fa[c]=x;
        dep[c]=dep[x]+1;
        dfs(c);
    }
    mk[x]=0;
}
void dfs(int rt,int x,int nw=1){
    mk[x]=1;
    // cerr<<rt<<" "<<x<<" "<<nw<<endl;
    if(x>rt&&v[x]-v[rt]==dep[x]+kk){
        int to=nw;
        if(op&&k&&k<=dep[x]){
            int c=up[x];
            for(auto d:p[c]){
                if(d==fa[c])continue;
                if(d==ut[x])continue;
                int sl=0;
                for(auto e:jj[d])sl+=e<x;
                to=to*(sl+1)%mods;
            }
        }
        if(op)res+=to;
        else res++;
        //   cerr<<rt<<" "<<x<<" "<<to<<endl;
    }
    if(!kk){
        if(x>rt&&v[x]-v[rt]==dep[x]+kk)nw=nw*2%mods;
    }else{
        int sms=1;
        for(auto c:p[x]){
            if(mk[c])continue;
            qz[c]=sms;
            sms=sms*(jj[c].size()+1)%mods;
        }
        reverse(p[x].begin(),p[x].end());
        sms=1;
        for(auto c:p[x]){
            if(mk[c])continue;
            hz[c]=sms;
            sms=sms*(jj[c].size()+1)%mods;
        }
        reverse(p[x].begin(),p[x].end());
    }
    for(auto c:p[x]){
        if(mk[c])continue;
        int to=nw;
        if(op&&k&&k<=dep[x]){
            int d=ut[x];
            to=to*qz[d]%mods*hz[d]%mods;
        }
        dfs(rt,c,to);
    }
    mk[x]=0;
}
signed main(){
    //   freopen("in.txt","r",stdin);
    //    freopen("out.txt","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n>>k;
        e.clear();
        pw[0]=1;
        for(int i=1;i<=n;i++)pw[i]=pw[i-1]*2%mods;
        for(int i=1;i<=n;i++)p[i].clear(),c[i]=0;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            e.push_back({x,y});
        }
        for(int i=1;i<=n;i++)cin>>w[i],g[i]=i;
        sort(g+1,g+n+1,[&](int a,int b){
            return w[a]<w[b];
        });
        for(int i=1;i<=n;i++)v[i]=w[g[i]],wz[g[i]]=i;
        for(auto [x,y]:e){
            x=wz[x];y=wz[y];
        //    cerr<<x<<"d"<<y<<endl;
            p[x].push_back(y);
            p[y].push_back(x);
        }
        if(k>0||k%2)op=0;
        else op=1;
        kk=k;
        k=-k/2;
        res=n;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)jl[j].clear(),jj[j].clear();
            dep[i]=fa[i]=0;rt=i;
            dfs(i);
            dfs(i,i);
        }
        cout<<res%mods<<"\n";
    }
}