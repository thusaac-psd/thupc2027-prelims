#pragma GCC optimize("2,3,Ofast,-ftree-vectorize")
#include<bits/extc++.h>
using namespace std;

using ull=unsigned long long;
const int N=150005,M=16000005;
const int bs=131;

int n,tot;
string s[N];
vector<int>pr[N],sf[N];

#pragma pack(1)
struct Pr{
    ull p;
    int q;
};
#pragma pack()

struct Hsh{
    static const int S=1048576*2;
    vector<Pr>buc[S];
    int id(ull x,bool o){
        auto&bc=buc[x&(S-1)];
        for(auto[y,z]:bc)if(x==y)return z;
        if(!o)return tot+1;
        bc.push_back({x,++tot});
        return tot;
    }
    void ooo(){
        for(int i=0;i<S;i++)vector<Pr>().swap(buc[i]);
    }
}hs;

int dfc,top,scc,st[M],low[M],dfn[M],fa[M],bel[M];
int dg[M],gr[M*2];
bitset<M>ins;

int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}

void tarjan(int u){
    low[u]=dfn[u]=++dfc;
    ins[u]=1;
    st[++top]=u;
    for(int i=dg[u];i<dg[u+1];i++){
        int v=gr[i];
        if(!dfn[v])tarjan(v),low[u]=min(low[u],low[v]);
        else if(ins[v])low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u]){
        scc++;
        do{
            int t=st[top];
            bel[t]=scc;
            ins[t]=0;
        }while(st[top--]!=u);
    }
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n;
    tot=n;
    int lim=M;
    for(int i=1;i<=n;i++){
        // cin>>s[i];
        s[i]=string(6500000,'a'+i);
        lim=min(lim,(int)s[i].size());
        ull h=0;
        pr[i].reserve(s[i].size()+1);
        sf[i].reserve(s[i].size()+1);
        pr[i].push_back(hs.id(0,1));
        sf[i].push_back(hs.id(0,1));
        for(char c:s[i]){
            h=h*bs+c;
            pr[i].push_back(hs.id(h,1));
        }
    }
    for(int i=1;i<=n;i++){
        ull mul=1,h=0;
        for(int j=s[i].size()-1;j>=0;j--){
            h+=s[i][j]*mul,mul*=bs;
            sf[i].push_back(hs.id(h,0));
        }
    }
    hs.ooo();
    for(int i=1;i<=n;i++)string().swap(s[i]);
    for(int i=1;i<=tot+1;i++)fa[i]=i;
    int l=0,r=lim;
    while(l<r){
        int mid=(r-l>10?l+(r-l)*0.2:(l+r+1)/2);
        vector<int>V;
        vector<pair<int,int>>e;
        e.reserve((r-mid+1)*n*2);
        for(int j=mid;j<=r;j++)for(int i=1;i<=n;i++){
            int u=i,v=sf[i][j];
            e.emplace_back(find(u),find(v));
            V.push_back(find(u)),V.push_back(find(v));
            u=pr[i][j],v=i;
            e.emplace_back(find(u),find(v));
            V.push_back(find(u)),V.push_back(find(v));
        }
        for(int i=0;i<=tot+1;i++)dg[i]=0;
        for(auto[u,v]:e)dg[u]++;
        for(int i=1;i<=tot+1;i++)dg[i]+=dg[i-1];
        for(auto[u,v]:e)gr[--dg[u]]=v;
        for(int u:V)if(!dfn[u])tarjan(u);
        for(int u:V)dfn[u]=low[u]=0;
        dfc=top=0;
        bool ok=1;
        for(int i=1;i<=n;i++)ok&=bel[find(i)]==bel[find(1)];
        if(ok){
            l=mid;
        }else{
            for(auto[u,v]:e)if(bel[u]==bel[v])fa[find(u)]=find(v);
            r=mid-1;
        }
    }
    cout<<l<<endl;
    return 0;
}