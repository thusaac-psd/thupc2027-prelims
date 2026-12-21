#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+7;
int T,n,a[N],dp1[N][2],dp2[N][2],dp3[N][2],dp4[N][2];
vector<int>e[N];
int fa[N];
void dfs(int x,int f){
    fa[x]=f;
    dp1[x][0]=dp1[x][1]=0;
    for(auto v:e[x]){
        if(v==f)continue;
        dfs(v,x);
        dp1[x][0]=max(dp1[x][0],dp1[v][0]);
        dp1[x][1]=max(dp1[x][1],dp1[v][1]);
    }
    int h=dp1[x][0]-dp1[x][1]+a[x];
    if(h>0)dp1[x][1]+=h;
    else dp1[x][0]-=h;
    return;
}
void dfs2(int x,int f){
    dp2[x][0]=dp2[x][1]=0;
    int g=0,h=0;
    //if(f){
    for(auto v:e[f]){
        if(v!=fa[f]&&v!=x)
            g=max(g,dp1[v][0]),
            h=max(h,dp1[v][1]);
    }
    g=max(g,dp2[fa[f]][0]);
    h=max(h,dp2[fa[f]][1]);
    dp4[x][0]=dp3[f][0];
    dp4[x][1]=dp3[f][1];
    for(auto v:e[f]){
        if(v!=fa[f]&&v!=x)
            dp4[x][0]=max(dp4[x][0],dp1[v][0]),
            dp4[x][1]=max(dp4[x][1],dp1[v][1]);
    }
    g=max(g,dp2[f][0]);
    h=max(h,dp2[f][1]);
    //if(x==3)cout<<g<<" "<<h<<"++++\n";
    int vl=g-h+a[f];
    if(vl>0)h+=vl;
    else g-=vl;
    //}
    dp3[x][0]=dp2[x][0]=g;
    dp3[x][1]=dp2[x][1]=h;
    int vv=g-h+a[x];
    if(vv>0)dp2[x][1]+=vv;
    else dp2[x][0]-=vv;
    for(auto v:e[x]){
        if(v!=f){
            dfs2(v,x);
        }
    }
    return;
}
int work(int u,int v){
    int c=0,f=0,g=0,h=0;
    for(auto t:e[v]){
        if(t==u)continue;
        c=max(c,dp1[t][0]);
        f=max(f,dp1[t][1]);
    }
    //cout<<c<<" "<<f<<"\n";
    g=dp4[v][0],h=dp4[v][1];
    //cout<<u<<"___"<<e[u].size()<<"\n";
    swap(c,g);swap(f,h);
    //cout<<c<<" "<<f<<"\n";
    int x=a[u]+c-f;
    int y=a[v]+g-h;
    if(x<0)x+=min(-x,g);
    else x-=min(x,h);
    if(y<0)y+=min(-y,c);
    else y-=min(y,f);
    int as=c+f+g+h;
    if(x>=0&&y>=0)as+=max(x,y);
    else if(x<=0&&y<=0)as+=max(-x,-y);
    else as+=abs(x)+abs(y);
    //cout<<dp4[4][0]<<" "<<dp4[4][1]<<"___"<<as<<"\n";
    //if(u==1&&v==2)cout<<u<<" "<<v<<" "<<as<<"\n";
    //if(u==3&&v==4)exit(0);
    return as;
}
signed main(){
    ios::sync_with_stdio(0);
    cin>>T;
    while(T--){
        cin>>n;
        int ans=0;
        //cout<<"+++"<<"\n";
        //return 0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            ans+=abs(a[i]);
            dp1[i][0]=dp1[i][1]=0;
            dp2[i][0]=dp2[i][1]=0;
            dp3[i][0]=dp3[i][1]=0;
            dp4[i][0]=dp4[i][1]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        dfs2(1,0);
        for(int i=1;i<=n;i++){
            int x=max(dp1[i][0],dp2[i][0]);
            int y=max(dp1[i][1],dp2[i][1]);
            int as=x+y+abs(a[i]+x-y);
            ans=min(ans,as);
        }
        for(int i=1;i<=n;i++){
            if(fa[i])ans=min(ans,work(fa[i],i));
            //cout<<dp4[i][0]<<" "<<dp4[i][1]<<"\n";
        }
        for(int i=1;i<=n;i++)e[i].clear();
        cout<<ans<<"\n";
    }
    return 0;
}