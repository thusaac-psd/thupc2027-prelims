#include<cstdio>
#include<algorithm>
#include<vector>
#define N 2005
using namespace std;

constexpr int mod=1e9+7;
int T,n,k,ans,a[N];
int pw2[N],inv[N];
int tot,head[N],nxt[N*2],ver[N*2];
int dep[N],bel[N],cur[N];
vector<int> cnt[N];
void insert(int x,int y) {
    ver[++tot]=y,nxt[tot]=head[x],head[x]=tot;
}
void dfs1(int x,int fa,int root) {
    if(x!=root&&make_pair(a[x],x)<make_pair(a[root],root)) {
        if(a[x]+dep[x]+k==a[root]) ans=(ans+1)%mod;
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs1(y,x,root);
    }
}
void dfs2(int x,int fa,int root,int now) {
    if(x!=root&&make_pair(a[x],x)<make_pair(a[root],root)) {
        if(a[x]+dep[x]==a[root]) ans=(ans+pw2[now++])%mod;
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs2(y,x,root,now);
    }
}
int top,st[N];
void dfs3(int x,int fa,int root) {
    st[++top]=x;
    if(x!=root&&make_pair(a[x],x)<make_pair(a[root],root)) {
        if(a[x]+dep[x]+k==a[root]) {
            cnt[bel[x]=st[top-(-k/2-1)]].push_back(x); // 先跳到 (-k/2)-1 级祖先，方便辨认儿子
        }
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs3(y,x,root);
    }
    top--;
}
void dfs4(int x,int fa,int root,int now) {
    int pr=1; vector<int> all;
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        cur[y]=0;
        for(auto u:cnt[y]) all.push_back(u);
    }
    sort(all.begin(),all.end()),reverse(all.begin(),all.end());
    for(auto u:all) {
        int y=bel[u];
        pr=1ll*pr*inv[cur[y]+1]%mod;
        ans=(ans+1ll*now*pr)%mod;
        cur[y]++,pr=1ll*pr*(cur[y]+1)%mod;
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dfs4(y,x,root,1ll*now*pr%mod*inv[(int)cnt[y].size()+1]%mod);
    }
}
void init(int n) {
    pw2[0]=inv[1]=1;
    for(int i=1;i<=n;i++) pw2[i]=pw2[i-1]*2ll%mod;
    for(int i=2;i<=n;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
int main() {
    scanf("%d",&T);
    XJX:while(T--) {
        tot=0;
        for(int i=1;i<=n;i++) head[i]=0;
        scanf("%d%d",&n,&k),init(n);
        for(int i=1,x,y;i<n;i++) {
            scanf("%d%d",&x,&y),insert(x,y),insert(y,x);
        }
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        ans=n;
        for(int i=1;i<=n;i++) {
            dep[i]=0;
            if(k>0||k%2!=0) {
                dfs1(i,0,i);
            }
            else if(k==0) {
                dfs2(i,0,i,0);
            }
            else {
                fill(cnt+1,cnt+n+1,vector<int>());
                dfs3(i,0,i),dfs4(i,0,i,1);
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}