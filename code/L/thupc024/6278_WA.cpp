#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fi first
#define se second
const int mod=1e9+7;
#define int long long
int n,k,a[2005],mi[2005],ans;
vector<int>G[2005];
void Add(int&x,int y){(x+=y)>=mod?x-=mod:0;}
void dfs0(int u,int fa,int dep,int cnt,int s){
    if(u!=s&&a[u]==a[s]+dep){
        Add(ans,mi[cnt]);
        cnt++;
    }
    for(int v:G[u]){
        if(v==fa)continue;
        dfs0(v,u,dep+1,cnt,s);
    }
}
int dis[2005][2005];
void dfsd(int rt,int u,int fa,int dep){
    dis[rt][u]=dep;
    for(int v:G[u]){
        if(v==fa)continue;
        dfsd(rt,v,u,dep+1);
    }
}
int stk[2005],C;
// int sumX[2005],sumZ[2005],cntX[2005],cntZ[2005];
pii mid[2005];
int sz;
map<int,int>lt,rt;
map<int,int>lm[2005],rm[2005];
map<int,map<int,int> >lcnt,rcnt,mcnt;

int C2(int x){return x*(x-1)/2%mod;}
int C3(int x){return x*(x-1)*(x-2)/6%mod;}
void dfs(int id,int u,int fa,int dep){
    if(dep==C){
        mid[sz]={a[u],id};sz++;
        mcnt[a[u]][id]++;
    }
    else if(dep>C){
        int L=a[u]+dep,R=a[u]-dep;
        lt[L]++,lm[id][L]++,lcnt[L][id]++;
        rt[R]++,rm[id][R]++,rcnt[R][id]++;
    }
    for(int v:G[u]){
        if(v==fa)continue;
        dfs(id,v,u,dep+1);
    }
}
void count3(int O){
    if(G[O].size()<3)return;
    int du=G[O].size();
    sz=0;
    lt.clear(),rt.clear();
    lcnt.clear(),rcnt.clear(),mcnt.clear();
    for(int i=1;i<=du;i++)lm[i].clear(),rm[i].clear();
    int ID=0;
    for(int v:G[O]){
        dfs(++ID,v,O,1);
    }
    for(int i=0;i<sz;i++){//a[x]<a[y]<a[z];
        auto [av,bv]=mid[i];
        int Lv=av+C,Rv=av-C;
        int Ut=lt.count(Lv)?lt[Lv]:0;
        int Wt=rt.count(Rv)?rt[Lv]:0;
        int Ub=lm[bv].count(Lv)?lm[bv][Lv]:0;
        int Wb=rm[bv].count(Rv)?rm[bv][Lv]:0;
        int cr=0;
        for(int B=1;B<=du;B++){
            int lb=lm[B].count(Lv)?lm[B][Lv]:0;
            int rb=rm[B].count(Rv)?rm[B][Rv]:0;
            cr+=lb*rb;
        }
        Add(ans,((Ut-Ub)*(Wt-Wb)%mod-cr+Ub*Wb%mod+mod)%mod);
    }
    for(auto &IT:mcnt){//a[x]=a[y]<a[z]
        int av=IT.fi;
        auto &mp=IT.se;
        int sum1=0,sum2=0;
        for(auto &[x,y]:mp){
            sum1+=y;
            sum2+=C2(y);
        }
        int pcnt=C2(sum1)-sum2;
        auto it=rcnt.find(av-C);
        if(it==rcnt.end())continue;
        auto &hmp=it->se;
        int tot=0;
        for(auto [x,y]:hmp)tot+=y;
        int add=tot*pcnt;
        for(auto [x,y]:mp){
            int tt=0;
            auto itb=hmp.find(x);
            if(itb!=hmp.end())tt=itb->se;
            add-=tt*y*(sum1-y);
        }
        Add(ans,(add%mod+mod)%mod);
    }

    for(auto &IT:mcnt){//a[x]<a[y]=a[z]
        int av=IT.fi;
        auto &mp=IT.se;
        int sum1=0,sum2=0;
        for(auto &[x,y]:mp){
            sum1+=y;
            sum2+=C2(y);
        }
        int pcnt=C2(sum1)-sum2;
        auto it=lcnt.find(av-C);
        if(it==lcnt.end())continue;
        auto &hmp=it->se;
        int tot=0;
        for(auto [x,y]:hmp)tot+=y;
        int add=tot*pcnt;
        for(auto [x,y]:mp){
            int tt=0;
            auto itb=hmp.find(x);
            if(itb!=hmp.end())tt=itb->se;
            add-=tt*y*(sum1-y);
        }
        Add(ans,(add%mod+mod)%mod);
    }

    for(auto &IT:mcnt){//a[x]=a[y]=a[z]
        auto &mp=IT.se;
        int tot=0;
        for(auto [x,y]:mp)tot+=y;
        int add=C3(tot),dec=0;

        for(auto [x,y]:mp){
            dec+=C2(y)*(tot-y)+C3(y);
        }
        Add(ans,((add-dec)%mod+mod)%mod);
    }
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i=1;i<=n;i++)cin>>a[i];
    ans=n;
    if(k==0){
        for(int s=1;s<=n;s++)dfs0(s,0,0,0,s);
    }
    else{
        for(int s=1;s<=n;s++)dfsd(s,s,0,0);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(abs(a[i]-a[j])==dis[i][j]+k)ans++;
            }
        }
        ans%=mod;
    }
    //
    // cout<<"**"<<ans<<endl;
    if(k>=0||k%2!=0||(-k)/2>n){
        cout<<ans<<'\n';
        return;
    }
    // if(k<0&&k%2==0){
        //|S|=3
        //支配对？
        /*
    (x,y,z) 搜
    (rt,u,fa,dep)
    u 作为 a[u] 最小/大分别计数？
    数交点 O。
    y -> x~z 路径的距离是 k/2
    交点在 x~z 路径上
    固定 y=rt 找 u=x/u=z
        */
    C=(-k)/2;
    for(int O=1;O<=n;O++){
        count3(O);
    }
    /*
    for(int s=1;s<=n;s++){
        for(int i=1;i<=n;i++)sumX[i]=sumZ[i]=cntX[i]=cntZ[i]=0;
        cerr<<"RT: "<<s<<endl;
        dfs(s,s,0,0);
        
        for(int O=1;O<=n;O++)cerr<<sumX[O]<<' ';
        cerr<<endl;
        for(int O=1;O<=n;O++)cerr<<sumZ[O]<<' ';
        cerr<<endl;

        for(int O=1;O<=n;O++){
            Add(ans,sumX[O]*sumZ[O]%mod);
        }
        // cerr<<" "<<ans<<endl;
        for(int u=1;u<=n;u++){
            Add(ans,mod-cntX[u]*cntZ[u]%mod);//
        }
    }
    // }
    */
    cout<<ans<<endl;
}
//！！！！！一遍过？！
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    mi[0]=1;
    for(int i=1;i<=2002;i++)mi[i]=mi[i-1]*2%mod;
    while(T--)solve();
    return 0;
}