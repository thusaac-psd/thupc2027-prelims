#pragma GCC optimize("2,3,Ofast,-ftree-vectorize")
#include<bits/extc++.h>
using namespace std;

using ull=unsigned long long;
const int N=150005,M=18000005;
const int bs=131;

int n,tot;
int dg[M],gr[M*2];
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
}hs;

int dfc,top,st[M],low[M],dfn[M];
bool fl,ins[M];

void tarjan(int u){
    low[u]=dfn[u]=++dfc;
    ins[u]=1;
    st[++top]=u;
    for(int i=dg[u];i<dg[u+1];i++){
        int v=gr[i];
        // cerr<<u<<" "<<v<<endl;
        if(!dfn[v])tarjan(v),low[u]=min(low[u],low[v]);
        else if(ins[v])low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u]){
        int ct=0;
        do{
            int t=st[top];
            ct+=(1<=t&&t<=n);
        }while(st[top--]!=u);
        if(ct&&ct<n){
            // cerr<<ct<<endl;
            throw 0;
        }
    }
}

bool chk(int lim){
    for(int i=0;i<=tot+1;i++)dg[i]=0;
    // cerr<<"chk "<<lim<<endl;
    for(int i=1;i<=n;i++){
        dg[i]+=pr[i].size()-lim;
        for(int j=lim;j<pr[i].size();j++){
            dg[pr[i][j]]++;
        }
    }
    for(int i=1;i<=tot+1;i++)dg[i]+=dg[i-1];
    for(int i=0;i<=dg[tot];i++)gr[i]=0;
    for(int i=1;i<=n;i++)for(int j=lim;j<pr[i].size();j++){
        gr[--dg[i]]=sf[i][j];
        gr[--dg[pr[i][j]]]=i;
    }
    for(int i=1;i<=tot;i++)low[i]=dfn[i]=ins[i]=0;
    fl=dfc=top=0;
    try{tarjan(1);}catch(...){return 0;}
    return 1;
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n;
    tot=n;
    int lim=M;
    for(int i=1;i<=n;i++){
        cin>>s[i];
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
        reverse(s[i].begin(),s[i].end());
        ull mul=1,h=0;
        for(char c:s[i]){
            h+=c*mul,mul*=bs;
            sf[i].push_back(hs.id(h,0));
        }
    }
    // cerr<<1.*clock()/CLOCKS_PER_SEC<<endl;
    // int R=1;
    // while(R<=lim&&chk(R))R*=2;
    int l=1,r=lim,ans=0;
    while(l<=r){
        int m=l+(r-l)*0.382;
        if(chk(m))ans=m,l=m+1;
        else r=m-1;
    }
    cout<<ans<<endl;
    return 0;
}