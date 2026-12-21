#include<cstdio>
#include<algorithm>
#define N 2005
using namespace std;

constexpr int mod=1e9+7;
int T,n,k,ans,a[N],cnt[N],pw2[N];
int tot,head[N],nxt[N*2],ver[N*2];
int dep[N];
void insert(int x,int y) {
    ver[++tot]=y,nxt[tot]=head[x],head[x]=tot;
}
void dfs1(int x,int fa,int root) {
    if(x!=root) {
        if(a[x]+dep[x]+k==a[root]) ans=(ans+1)%mod;
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs1(y,x,root);
    }
}
void dfs2(int x,int fa,int root,int now) {
    if(x!=root) {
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
            cnt[st[top-(-k/2-1)]]++; // 先跳到 (-k/2)-1 级祖先，方便辨认儿子
        }
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs3(y,x,root);
    }
    top--;
}
void dfs4(int x,int fa,int root,int now) {
    int sum=0;
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])!=fa) sum+=cnt[y];
    }
    if(sum>0) ans=(ans+1ll*pw2[now]*(pw2[sum]-1+mod))%mod;
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dfs4(y,x,root,now+sum-cnt[y]);
    }
}
void dfs5(int x,int fa,int root) {
    if(x!=root&&make_pair(a[x],x)<make_pair(a[root],root)) {
        if(a[x]+dep[x]+k==a[root]) ans=(ans+1)%mod;
    }
    for(int i=head[x],y;i;i=nxt[i]) {
        if((y=ver[i])==fa) continue;
        dep[y]=dep[x]+1,dfs5(y,x,root);
    }
}
int main() {
    scanf("%d",&T);
    XJX:while(T--) {
        tot=0;
        for(int i=1;i<=n;i++) head[i]=0;
        scanf("%d%d",&n,&k);
        for(int i=1,x,y;i<n;i++) {
            scanf("%d%d",&x,&y),insert(x,y),insert(y,x);
        }
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        pw2[0]=1;
        for(int i=1;i<=n;i++) pw2[i]=pw2[i-1]*2ll%mod;
        ans=n;
        for(int i=1;i<=n;i++) {
            dep[i]=0;
            if(k>0) {
                dfs1(i,0,i);
            }
            else if(k==0) {
                dfs2(i,0,i,0);
            }
            else if((-k)%2==0) {
                fill(cnt+1,cnt+n+1,0);
                dfs3(i,0,i),dfs4(i,0,i,0);
            }
            else {
                dfs5(i,0,i);
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}