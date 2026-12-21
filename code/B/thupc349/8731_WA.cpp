#include <bits/stdc++.h>
using namespace std;
#include <bits/extc++.h>
using namespace __gnu_pbds;
int n,len[150010],pos[150010],rpos[150010],idfn[150010],irdfn[150010],l,r,mid,u;
bool flg;
string s[150010];
const int p=998244353,p1=1261368,p2=16961467;
const unsigned long long m=p2;
struct H {
    int a,b;
    inline unsigned long long val() const {
        return (unsigned long long)a<<32|b;
    }
    inline void preadd(int x,int &c,int &d) {
        a=(a+c*(x+1ll))%p;
        b=(b+d*(x+1ll))%p;
        c=1ll*c*p1%p;
        d=1ll*d*p2%p;
    }
    inline void sufadd(int x) {
        a=(1ll*p1*a+x+1)%p;
        b=(1ll*p2*b+x+1)%p;
    }
    inline void sufadd(int x,int &c,int &d) {
        a=(1ll*p1*a+x+1)%p;
        b=(1ll*p2*b+x+1)%p;
        c=1ll*c*p1%p;
        d=1ll*d*p2%p;
    }
};
int a[15000010],b[15000010];
struct TR {
    int tr[150010][26],tcnt,tag[15000010],to[15000010],cnt,dfn[15000010],ed[15000010],dcnt=1;
    bool sp[15000010];
    gp_hash_table<unsigned long long,int> mp;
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
    void dfs(int u,unsigned long long x) {
        mp.insert({x,u});
        dfn[u]=dcnt;
        if (sp[u]) ++dcnt;
        if (~tag[u]&&to[u]) {
            //a[to[u]]=(1ll*p1*a[u]+tag[u]+1)%p;
            //b[to[u]]=(1ll*p2*b[u]+tag[u]+1)%p;
            dfs(to[u],x*m+tag[u]+1);
        }
        else if (tag[u]==-1) {
            for (int i=0;i<=25;++i) if (tr[to[u]][i]) {
                //a[tr[to[u]][i]]=(1ll*p1*a[u]+i+1)%p;
                //b[tr[to[u]][i]]=(1ll*p2*b[u]+i+1)%p;
                dfs(tr[to[u]][i],x*m+i+1);
            }
        }
        ed[u]=dcnt;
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
    int v;
    unsigned long long a=0,b=1;
    for (int i=len[u]-mid+1;i<len[u];++i) a=a*m+(s[u][i]-'a'+1),b*=m;
    for (int i=len[u]-mid;~i;--i) {
        a+=b*(s[u][i]-'a'+1);
        b*=m;
        auto it=tr.mp.find(a);
        if (it==tr.mp.end()) continue;
        v=it->second;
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
    int v;
    unsigned long long a=0,b=1;
    for (int i=len[u]-mid+1;i<len[u];++i) a=a*m+(s[u][i]-'a'+1),b*=m;
    for (int i=mid-1;i<len[u];++i) {
        a+=b*(s[u][i]-'a'+1);
        b*=m;
        auto it=rev.mp.find(a);
        if (it==rev.mp.end()) continue;
        v=it->second;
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
    tr.dfs(0,0);
    rev.dfs(0,0);
    for (int i=1;i<=n;++i) {
        idfn[tr.dfn[pos[i]]]=i;
        irdfn[rev.dfn[rpos[i]]]=i;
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