#include<bits/stdc++.h>
#define ll long long
#define int long long
#define fr(i,j,k) for(register int i=j;i<=k;++i)
#define rf(i,j,k) for(register int i=j;i>=k;--i)
#define foredge(i,j) for(register int i=head[j];i;i=e[i].nxt)
#define pb push_back
#define Times printf("Time:%.3lf\n",clock()/CLOCKS_PER_SEC)
#define pii pair<int,int>
#define mk make_pair
using namespace std;
inline int read(){
	int x=0;
	bool f=0;
	char c=getchar();
	while(!isdigit(c)) f|=(c=='-'),c=getchar();
	while(isdigit(c)) x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writeln(int x){write(x); puts("");}
inline void writepl(int x){write(x); putchar(' ');}
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline int randfind(int l,int r){return rnd()%(r-l+1)+l;}
//inline void init(){
//	int t=read();
//	while(t--) work();
//}
const int Maxn=3e5+10;
struct node{
    int nxt,to;
    int w,id;
}e[Maxn<<1];
int head[Maxn],cnt;
int n,m;
unsigned int hs[Maxn];
int u[Maxn],v[Maxn],w[Maxn];
int S,vis[Maxn];
inline void init(){
    n=read();m=read();
    fr(i,1,m) u[i]=read(),v[i]=read(),w[i]=read();
    S=read();int siz=read();
    while(siz--){
        int x;
        x=read();
        vis[x]=1;
    }
}
vector<pii> vc[Maxn];
int dis[Maxn];
int father[Maxn],son[Maxn],idf[Maxn],ids[Maxn];
int pop[Maxn];
vector<int> lstf,lsts;
inline void Part1(){
    fr(i,1,n) dis[i]=Maxn*10,father[i]=-1;
    queue<int> q;q.push(S);father[S]=0;dis[S]=0;
    fr(i,1,m){
        vc[u[i]].pb(mk(v[i],i));
    }
    fr(i,1,n) pop[i]=0;
    while(!q.empty()){
        int x=q.front();q.pop();
        // cout<<x<<endl;
        if(pop[x]) continue;pop[x]=1;lstf.pb(x);
        for(auto p:vc[x]){
            int y=p.first;int id=p.second;
            // cout<<y<<' '<<id<<endl;
            if(dis[y]>dis[x]+1){
                dis[y]=dis[x]+1;
                father[y]=x;
                // cout<<"*"<<y<<' '<<x<<endl;
                idf[y]=id;
                q.push(y);
            }
        }
    }
}
inline void Part2(){
    fr(i,1,n) dis[i]=Maxn*10,son[i]=-1;
    fr(i,1,n) vector<pii> ().swap(vc[i]);
    queue<int> q;
    fr(i,1,n) if(vis[i]){
        q.push(i);dis[i]=0;son[i]=0;
    }
    fr(i,1,m){
        vc[v[i]].pb(mk(u[i],i));
    }
    fr(i,1,n) pop[i]=0;
    while(!q.empty()){
        int x=q.front();q.pop();
        if(pop[x]) continue;pop[x]=1;lsts.pb(x);
        for(auto p:vc[x]){
            int y=p.first;int id=p.second;
            if(dis[y]>dis[x]+1){
                dis[y]=dis[x]+1;
                ids[y]=id;son[y]=x;
                q.push(y);
            }
        }
    }
}
int sf[Maxn],ss[Maxn];
map<unsigned int,int> mp;
inline void work(){
    Part1();Part2();
    fr(i,1,m){
        if(father[u[i]]==-1 || son[v[i]]==-1) continue;
        int now=rnd();
        hs[i]^=now;sf[u[i]]^=now;ss[v[i]]^=now;
    }
    reverse(lstf.begin(),lstf.end());
    for(int i:lstf){
        hs[idf[i]]^=sf[i];
        sf[father[i]]^=sf[i];
    }
    reverse(lsts.begin(),lsts.end());
    for(int i:lsts){
        hs[ids[i]]^=ss[i];
        ss[son[i]]^=ss[i];
    }
    // fr(i,1,n) cout<<i<<' '<<hs[i]<<' '<<father[i]<<' '<<son[i]<<endl;
    int ans=0;
    fr(i,1,m){
        if(father[u[i]]==-1 || son[v[i]]==-1) continue;
        int now=hs[i];
        if(!mp.count(now)) {mp[now]=w[i];ans+=w[i];continue;}
        ans-=mp[now];mp[now]=min(mp[now],w[i]);ans+=mp[now];
    }
    int maxn=0;
    fr(i,1,m){
        if(father[u[i]]==-1 || son[v[i]]==-1) continue;
        int now=hs[i];maxn=max(maxn,mp[now]);
    }ans-=maxn;
    cout<<ans<<endl;
}
signed main(){
	// freopen("_input.in","r",stdin);
	// freopen("_output.out","w",stdout);
    init();work();
    // printf("\nTIME:%.3lf",(double)clock()/CLOCKS_PER_SEC);
	return 0;
}