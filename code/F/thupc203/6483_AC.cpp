#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll a[200100];
int n,C;
map<ll,int>id;
#define pi pair<int,int>
#define fi first
#define se second
vector<array<int,3> >g[200100];
ll p2[70],p3[70];
int N,fa[1000100];
vector<int>o[70][70],p[70][70];
bool gg;
int mx,my;
bool gx(){
    bool oo=0;
    while(mx>=0&&!gg){
        bool fl=1;
        for(int i=0;i<=my;i++)fl&=o[mx][i].empty();
        if(fl){
            oo=1;
            for(int i=0;i<=my;i++)for(int o:p[mx][i]){
                if(!mx)gg=1;
                else{
                    fa[N+1]=fa[N+2]=o;
                    p[mx-1][i].push_back(N+1);
                    p[mx-1][i].push_back(N+2);
                    N+=2;
                }
                if(N>n*3){gg=1;break;}
            }
            mx--;
        }
        else break;
    }
    return oo;
}
bool gy(){
    bool oo=0;
    while(my>=0&&!gg){
        bool fl=1;
        for(int i=0;i<=mx;i++)fl&=o[i][my].empty();
        if(fl){
            oo=1;
            for(int i=0;i<=mx;i++)for(int o:p[i][my]){
                if(!my)gg=1;
                else{
                    fa[N+1]=fa[N+2]=fa[N+3]=o;
                    p[i][my-1].push_back(N+1);
                    p[i][my-1].push_back(N+2);
                    p[i][my-1].push_back(N+3);
                    N+=3;
                }
                if(N>n*3){gg=1;break;}
            }
            my--;
        }
        else break;
    }
    return oo;
}
void fuc(){
    for(int i=0;i<=mx;i++)while(!o[i][my].empty()&&!p[i][my].empty()){
        int u=o[i][my].back(),v=p[i][my].back();
        fa[u]=v;o[i][my].pop_back();p[i][my].pop_back();
    }
    for(int i=0;i<=my;i++)while(!o[mx][i].empty()&&!p[mx][i].empty()){
        int u=o[mx][i].back(),v=p[mx][i].back();
        fa[u]=v;o[mx][i].pop_back();p[mx][i].pop_back();
    }
}
vector<int>G[1001000];
int dfs(int x){
    if(G[x].empty())return x;
    if(G[x].size()==1)return G[x][0];
    if(G[x].size()==2){
        int u=dfs(G[x][0]),v=dfs(G[x][1]);
        if(u>v)swap(u,v);
        printf("2 %d %d\n",u,v);
        return u;
    }
    int u=dfs(G[x][0]),v=dfs(G[x][1]),w=dfs(G[x][2]);
    if(u>v)swap(u,v);
    if(u>w)swap(u,w);
    printf("3 %d %d %d\n",u,v,w);
    return u;
}
void sol(){
    gg=0;
    C=0;id.clear();
    g[1].clear();
    scanf("%lld",&n);
    for(int i=1;i<=n;i++){
        scanf("%lld",&a[i]);
        int x=0,y=0;ll v=a[i];
        while(!(v%2))v/=2,x++;
        while(!(v%3))v/=3,y++;
        if(!id[v])id[v]=++C;
        g[id[v]].push_back({x,y,i});
    }
    if(C>1){puts("No");return;}
    N=n;
    for(int i=1;i<=n*3;i++)fa[i]=0;
    for(int ip=1;ip<=C;ip++){
        ll S=0;
        for(auto it:g[ip])S+=p2[it[0]]*p3[it[1]];
        int X=0,Y=0;
        while(!(S%2))S/=2,X++;
        while(!(S%3))S/=3,Y++;
        if(S>1){puts("No");return;}
        for(int i=0;i<=X;i++)for(int j=0;j<=Y;j++)o[i][j].clear(),p[i][j].clear();
        if(N>n*3){puts("No");return;}
        for(auto it:g[ip]){
            if(it[0]>X||it[1]>Y){puts("No");return;}
            o[it[0]][it[1]].push_back(it[2]);
        }
        N++;p[X][Y].push_back(N);
        mx=X,my=Y;
        fuc();
        while(gx()||gy())fuc();
        while(!gg&&mx>=0&&my>=0){
            if(gg){puts("No");return;}
            int w=-1;
            for(int i=0;i<=my;i++)if(!o[mx][i].empty()){w=i;break;}
            int z=-1;
            for(int i=w;i<=my;i++)if(!p[mx][i].empty()){z=i;break;}
            assert(z!=w);
            if(z==-1){gg=1;break;}
            int o=p[mx][z].back();p[mx][z].pop_back();
            fa[N+1]=fa[N+2]=fa[N+3]=o;
            p[mx][z-1].push_back(N+1);
            p[mx][z-1].push_back(N+2);
            p[mx][z-1].push_back(N+3);
            N+=3;if(N>n*3){gg=1;break;}
            fuc();while(gx()||gy())fuc();
        }
        if(gg){puts("No");return;}
    }
    puts("Yes");
    for(int i=1;i<=N;i++)G[i].clear();
    for(int i=1;i<=N;i++)if(fa[i])G[fa[i]].push_back(i);
    printf("%d\n",N-n*2);
    for(int i=1;i<=N;i++)if(!fa[i])dfs(i);
}
int main(){
    p2[0]=1;
    for(int i=1;i<=60;i++)p2[i]=2*p2[i-1];
    p3[0]=1;
    for(int i=1;i<=60;i++)p3[i]=3*p3[i-1];
    int T;cin>>T;while(T--)sol();
    return 0;
}