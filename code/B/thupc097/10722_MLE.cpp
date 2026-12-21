#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#define ll long long
using namespace std;
const ll mod=998244353,B=27;
typedef pair < int,int > pii;
int n;
vector < int > h;
int top[150005];
vector < ll > powb;
int lsh,len[15000005],topnodes,dfn[400005],stk[400005],low[400005],cnt,topscc,scc[400005],topx,maxs;
string s[150005];
bool vis[400005],instk[400005];
vector < int > pre[150005],suf[150005];
vector < pii > tmp;
vector < int > bkt[15000005][2],to[400005];
unordered_map < int,int > exs;
int query(int l,int r){
    return ((h[r]-h[l-1]*powb[r-l+1]%mod)%mod+mod)%mod;
}
void dfs(int u){
    vis[u]=true;
    dfn[u]=low[u]=++cnt;
    stk[++topx]=u;
    instk[u]=true;
    for(int v:to[u]){
        if(!vis[v]){
            dfs(v);
            low[u]=min(low[u],low[v]);
        } 
        else if(instk[v]) low[u]=min(low[u],dfn[v]); 
    }
    if(dfn[u]==low[u]){
        topscc++;
        do{
            scc[stk[topx]]=topscc;
            instk[stk[topx]]=false;
            topx--;
        }while(stk[topx+1]!=u);
    }
}
bool chk(int k){
    topnodes=n;
    topscc=0;
    for(int i=1;i<=lsh;i++){
        if(k<=len[i]){
            // cerr<<bkt[i][0].size()<<" "<<bkt[i][1].size()<<endl;
            topnodes++;
            for(int u:bkt[i][0]) to[u].push_back(topnodes);
            for(int u:bkt[i][1]) to[topnodes].push_back(u);
        }
    }
    for(int i=1;i<=topnodes;i++){
        if(!vis[i]){
            topx=0;
            cnt=0;
            dfs(i);
        }
    }
    bool flag=true;
    int st=scc[1];
    // for(int i=1;i<=topnodes;i++) cerr<<scc[i]<<" ";
    // cerr<<endl;
    for(int i=1;i<=n;i++){
        // cerr<<scc[i]<<endl;
        flag&=(st==scc[i]);
    }
    for(int i=1;i<=topnodes;i++) to[i].clear();
    for(int i=1;i<=topnodes;i++) scc[i]=0,vis[i]=false;
    return flag;
}
void bs(int l,int r){
    // cerr<<l<<" "<<r<<endl;
    if(l==r){
        cout<<l;
        exit(0);
    }
    int mid=(l+r)/2;
    if(chk(mid+1)) bs(mid+1,r);
    else bs(l,mid);
}
signed main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s[i];
        top[i]=s[i].length();
        maxs=max(maxs,(int)s[i].length());
        s[i]=" "+s[i];
    }
    powb.resize(maxs+5);
    powb[0]=1;
    for(int i=1;i<=maxs;i++) powb[i]=powb[i-1]*B%mod;
    h.resize(maxs+5);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=top[i];j++) h[j]=((h[j-1]*B)+(s[i][j]-'a'+1))%mod;
        pre[i].push_back(0);
        suf[i].push_back(0);
        for(int j=1;j<=top[i];j++) pre[i].push_back(query(1,j));
        for(int j=1;j<=top[i];j++) suf[i].push_back(query(j,top[i]));
    }
    h.clear();
    powb.clear();
    for(int i=1;i<=n;i++) s[i].clear();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=top[i];j++) tmp.push_back({pre[i][j],j});
        for(int j=1;j<=top[i];j++) tmp.push_back({suf[i][j],top[i]-j+1});
    }
    sort(tmp.begin(),tmp.end());
    for(auto p:tmp){
        int x=p.first,l=p.second;
        if(!exs[x]) exs[x]=++lsh,len[lsh]=l;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=top[i];j++) pre[i][j]=exs[pre[i][j]],bkt[pre[i][j]][0].push_back(i);
        for(int j=1;j<=top[i];j++) suf[i][j]=exs[suf[i][j]],bkt[suf[i][j]][1].push_back(i);
    }
    for(int i=1;i<=n;i++){

    }
    for(int i=1;i<=n;i++) pre[i].clear(),suf[i].clear();
    exs.clear();
    // cerr<<query(4,5)<<endl;
    // cerr<<chk(2);
    bs(0,maxs);
}
