#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,n,a[2000010],a1,a2;
vector<int>g[2000010],premin[2000010],premax[2000010],sufmin[2000010],sufmax[2000010];
int temp[2000010],cnt;
int minn[2][2000010],maxx[2][2000010];
int c[2][2000010];
int now[2000010];
int f[2000010];
bool vis[2000010];
int Find(int x){
    if(f[x]==x) return x;
    return f[x]=Find(f[x]);
}
void Union(int x,int y){
    int fx=Find(x),fy=Find(y);
    if(fx!=fy){
        f[fx]=fy;
        cnt--;
    }
}
bool cmp(int x,int y){
    return now[x]<now[y];
}
bool cmp2(int x,int y){
    return now[x]>now[y];
}
void dfs(int x,int fa){
    minn[0][x]=a[x];
    maxx[0][x]=a[x];
    for(int y:g[x]){
        if(y==fa) continue;
        dfs(y,x);
        minn[0][x]=min(minn[0][x],minn[0][y]);
        maxx[0][x]=max(maxx[0][x],maxx[0][y]);
    }
}
void dfs2(int x,int fa,int num1,int num2){
    //cerr<<x<<" "<<fa<<" "<<num1<<" "<<num2<<"ddd\n";
    if(x==1){
        minn[1][x]=a[x];
        maxx[1][x]=a[x];
    }else{
        minn[1][x]=min(a[x],min(num1,minn[1][fa]));
        maxx[1][x]=max(a[x],max(num2,maxx[1][fa]));
    }
    if((int)g[x].size()-(x!=1)==0) return;
    premin[x].resize((int)g[x].size());
    premax[x].resize((int)g[x].size());
    sufmin[x].resize((int)g[x].size());
    sufmax[x].resize((int)g[x].size());
    premin[x][0]=(g[x][0]==fa?1e18:minn[0][g[x][0]]);
    premax[x][0]=(g[x][0]==fa?-1e18:maxx[0][g[x][0]]);
    sufmin[x][(int)g[x].size()-1]=(g[x].back()==fa?1e18:minn[0][g[x].back()]);
    sufmax[x][(int)g[x].size()-1]=(g[x].back()==fa?-1e18:maxx[0][g[x].back()]);
    for(int i=1;i<(int)g[x].size()-1;i++){
        premin[x][i]=min(premin[x][i-1],(g[x][i]==fa?(int)1e18:minn[0][g[x][i]]));
        premax[x][i]=max(premax[x][i-1],(g[x][i]==fa?(int)-1e18:maxx[0][g[x][i]]));
    }
    for(int i=(int)g[x].size()-1;i>0;i--){
        sufmin[x][i]=min(sufmin[x][i+1],(g[x][i]==fa?(int)1e18:minn[0][g[x][i]]));
        sufmax[x][i]=max(sufmax[x][i+1],(g[x][i]==fa?(int)-1e18:maxx[0][g[x][i]]));
    }
    for(int i=0;i<g[x].size();i++){
        int y=g[x][i];
        if(y==fa) continue;
        dfs2(y,x,min((i==0?(int)1e18:premin[x][i-1]),(i==(int)g[x].size()-1?(int)1e18:sufmin[x][i+1])),max((i==0?(int)-1e18:premax[x][i-1]),(i==(int)g[x].size()-1?(int)-1e18:sufmax[x][i+1])));
    }
    c[0][x]=c[1][x]=0;
    for(int y:g[x]){
        if(y==fa) continue;
        c[0][x]=max(c[0][x],min(maxx[0][y],maxx[1][y]));
        c[1][x]=min(c[1][x],max(minn[0][y],minn[1][y]));
    }
}
signed main(){
    // freopen("h.in","r",stdin);
    // freopen("h.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=1;i<=n;i++){
            c[0][i]=c[1][i]=0;
            g[i].clear();
            premin[i].clear();
            premax[i].clear();
            sufmin[i].clear();
            sufmax[i].clear();
        }
        cin>>n;
        int mx=0,mn=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            temp[i]=i;
            mn=min(mn,a[i]);
            mx=max(mx,a[i]);
        }
        for(int i=1;i<n;i++){
            cin>>a1>>a2;
            g[a1].push_back(a2);
            g[a2].push_back(a1);
        }
        dfs(1,0);
        //cerr<<"aaaa\n";
        dfs2(1,0,0,0);
        //cerr<<"bbbb\n";
        int ans=1e18;
        for(int i=1;i<=n;i++){
            int tp=min(maxx[0][i],maxx[1][i]);
            tp=max(tp,c[0][i]);
            //cerr<<i<<" "<<tp<<"aaa\n";
            if(tp>0){
                now[i]=a[i]-tp;
            }else{
                now[i]=a[i];
            }
        }
        sort(temp+1,temp+1+n,cmp);
        for(int i=1;i<=n;i++){
            vis[i]=0;
        }
        int cur=0;
        temp[n+1]=0;
        cnt=0;
        for(int i=1;i<=n;i++){
            cnt++;
            vis[temp[i]]=1;
            for(int j:g[temp[i]]){
                if(vis[j]){
                    Union(j,temp[i]);
                }
            }
            cur+=(now[temp[i+1]]-now[temp[i]])*cnt;
        }
        ans=min(ans,mx+cur);
        for(int i=1;i<=n;i++){
            temp[i]=i;
            vis[i]=0;
        }
        for(int i=1;i<=n;i++){
            int tp=max(minn[0][i],minn[1][i]);
            tp=min(tp,c[1][i]);
            //cerr<<i<<" "<<tp<<"bbb\n";
            if(tp<0){
                now[i]=a[i]-tp;
            }else{
                now[i]=a[i];
            }
        }
        cnt=cur=0;
        sort(temp+1,temp+1+n,cmp2);
        for(int i=1;i<=n;i++){
            cnt++;
            vis[temp[i]]=1;
            for(int j:g[temp[i]]){
                if(vis[j]){
                    Union(j,temp[i]);
                }
            }
            cur+=(now[temp[i]]-now[temp[i+1]])*cnt;
        }
        ans=min(ans,-mn+cur);
        cout<<ans<<'\n';
    }
}