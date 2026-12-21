#include <bits/stdc++.h>
using namespace std;
#include <bits/extc++.h>
using namespace __gnu_pbds;
int n,len[150010],pos[150010],rpos[150010],idfn[150010],irdfn[150010],l,r,mid,u;
bool flg;
string s[150010];
vector<int> vp[150010],rvp[150010];
const long long p=(1ll<<61)-1,q=10488679147ll;
const int B=1<<23;
inline long long reduce(__int128 x) {
    x=(x>>61)+(x&p);
    return x>=p?x-p:x;
}
struct TR {
    int tr[150010][26],tcnt,tag[15000010],to[15000010],cnt,dfn[15000010],ed[15000010],dcnt=1,hd[B],nxt[1500010],st[15000010],stc;
    long long a[15000010];
    bool sp[15000010];
    inline int add(int u,int x) {
        if (!to[u]) {
            tag[u]=x;
            return to[u]=++cnt;
        }
        if (~tag[u]) {
            if (tag[u]==x) return to[u];
            ++tcnt;
            tr[tcnt][tag[u]]=to[u];
            tag[u]=-1;
            to[u]=tcnt;
            return tr[to[u]][x]=++cnt;
        }
        if (tr[to[u]][x]) return tr[to[u]][x];
        return tr[to[u]][x]=++cnt;
    }
    inline int findson(int u,int x) {
        if (~tag[u]) return tag[u]==x?to[u]:0;
        return tr[to[u]][x];
    }
    void dfs(int u) {
        int x=a[u]&B-1;
        nxt[u]=hd[x];
        hd[x]=u;
        dfn[u]=dcnt;
        if (sp[u]) ++dcnt;
        st[++stc]=u;
        int y=stc;
        while (~tag[u]&&to[u]) {
            a[to[u]]=reduce((__int128)q*a[u]+tag[u]+1);
            u=to[u];
            x=a[u]&B-1;
            nxt[u]=hd[x];
            hd[x]=u;
            dfn[u]=dcnt;
            if (sp[u]) ++dcnt;
            st[++stc]=u;
        }
        int z=stc;
        if (tag[u]==-1) {
            for (int i=0;i<=25;++i) if (tr[to[u]][i]) {
                a[tr[to[u]][i]]=reduce((__int128)q*a[u]+i+1);
                dfs(tr[to[u]][i]);
            }
        }
        for (int i=y;i<=z;++i) ed[st[i]]=dcnt;
    }
    inline int ffind(long long x) {
        for (int i=hd[x&B-1];~i;i=nxt[i]) if (a[i]==x) return i;
        return -1;
    }
} tr,rev;
struct DSU {
    int fa[150010];
    inline void init() {
        for (int i=1;i<=n+1;++i) fa[i]=i;
    }
    int find(int x) {
        return fa[x]==x?x:fa[x]=find(fa[x]);
    }
} dsu;
void dfs(int u) {
    for (int i=len[u]-mid;~i;--i) {
        int v=vp[u][i];
        if (v==-1) continue;
        int l=tr.dfn[v],r=tr.ed[v];
        int x=dsu.find(l);
        while (x<r) {
            dsu.fa[x]=x+1;
            dfs(idfn[x]);
            x=dsu.find(x);
        }
    }
}
void rdfs(int u) {
    for (int i=mid-1;i<len[u];++i) {
        int v=rvp[u][i];
        if (v==-1) continue;
        int l=rev.dfn[v],r=rev.ed[v];
        int x=dsu.find(l);
        while (x<r) {
            dsu.fa[x]=x+1;
            rdfs(irdfn[x]);
            x=dsu.find(x);
        }
    }
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    l=0;
    r=1e9;
    for (int i=1;i<=n;++i) {
        cin>>s[i];
        r=min(r,(len[i]=s[i].size())+1);
        for (char c:s[i]) pos[i]=tr.add(pos[i],c-'a');
        if (tr.sp[pos[i]]) {
            pos[i]=0;
            --n;
            --i;
            continue;
        }
        tr.sp[pos[i]]=1;
        for (int j=len[i]-1;~j;--j) rpos[i]=rev.add(rpos[i],s[i][j]-'a');
        rev.sp[rpos[i]]=1;
    }
    memset(tr.hd,-1,B<<2);
    memset(rev.hd,-1,B<<2);
    tr.dfs(0);
    rev.dfs(0);
    for (int i=1;i<=n;++i) {
        idfn[tr.dfn[pos[i]]]=i;
        irdfn[rev.dfn[rpos[i]]]=i;
        vp[i].resize(len[i]);
        long long a=0,b=1;
        for (int j=len[i]-1;~j;--j) {
            a=reduce((__int128)(s[i][j]-'a'+1)*b+a);
            b=reduce((__int128)q*b);
            vp[i][j]=tr.ffind(a);
        }
        rvp[i].resize(len[i]);
        a=0,b=1;
        for (int j=0;j<len[i];++j) {
            a=reduce((__int128)(s[i][j]-'a'+1)*b+a);
            b=reduce((__int128)q*b);
            rvp[i][j]=rev.ffind(a);
        }
    }
    while (r-l!=1) {
        mid=l+r>>1;
        dsu.init();
        for (int i=1;i<=n;++i) if (dsu.fa[i]==i) {
            dsu.fa[i]=i+1;
            u=idfn[i];
            dfs(u);
        }
        dsu.init();
        ++dsu.fa[rev.dfn[rpos[u]]];
        rdfs(u);
        flg=1;
        for (int i=1;i<=n;++i) if (dsu.fa[i]==i) flg=0;
        if (flg) l=mid;
        else r=mid;
    }
    cout<<l<<endl;
}