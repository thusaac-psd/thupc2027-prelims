#include <bits/stdc++.h>
#define rep(i,j,n) for (int i=j;i<=n;++i)
using namespace std;
vector<pair<int,int>> v;
int ea,eb;
void solve(int l,int r) {
    if (l==r) return;
    if (l+1==r) {if (!ea)ea=r;else eb=l;return;}
    int mid = (l+r+1+1)>>1;
    if (l+1<mid) {
        v.push_back({l+1,mid});
        solve(l+1, mid);
    }
    if (mid+1<r) {
        v.push_back({mid,r});
        solve(mid+1,r);
    }
}
constexpr int N = 1e5+5;
struct Segment_Tree {
    int tr[N<<2],tag[N<<2];
    inline int ls(int x) {return x<<1;}
    inline int rs(int x) {return (x<<1)|1;}
    void pushup(int x) {tr[x]=tr[ls(x)]+tr[rs(x)];}
    void pushdown(int x,int l,int r) {
        if (tag[x]!=-1) {
            int mid = (l+r)>>1;
            tag[ls(x)]=tag[rs(x)]=tag[x];
            tr[ls(x)] = (mid-l+1)*tag[x],tr[rs(x)] = (r-mid)*tag[x];
            tag[x]=-1;
        }
    }
    void modify(int x,int l,int r,int lt,int rt,int v) {
        if (lt>rt) return;
        if (lt<=l&&r<=rt) return tr[x] = (r-l+1)*v,tag[x] = v,void();
        pushdown(x,l,r);
        int mid = (l+r)>>1;
        if (lt<=mid) modify(ls(x),l,mid,lt,rt,v);
        if (mid<rt) modify(rs(x),mid+1,r,lt,rt,v);
        pushup(x);
    }
    int query(int x,int l,int r) {
        
        if (l==r) return l;
        int mid = (l+r)>>1;
        if (tr[ls(x)]) return query(ls(x),l,mid);
        else return query(rs(x),mid+1,r);
    }
    void build(int x,int l,int r) {
        tag[x]=-1;
        if (l==r) return tr[x]=1,void();
        int mid = (l+r)>>1;
        build(ls(x),l,mid),build(rs(x),mid+1,r);
        pushup(x);
    }
}seg;
int main() {
    // cin.tie(0),cout.tie(0);ios::sync_with_stdio(0);
    int n;cin >> n;seg.build(1, 1,n);
    if (n==4||n==5) {
        if (n==4) v.push_back({2,4}),v.push_back({3,4}),v.push_back({4,4});
        else v.push_back({2,5}),v.push_back({3,5}),v.push_back({4,5}),v.push_back({5,5});
    } else {
        solve(1,n);if (!eb) eb = ea;
        v.push_back({ea,eb});
    }
    cout << v.size() << endl;
    for (const auto[x,y]:v) cout << x << ' ' << y << endl;
    string s;cin >> s;
    for (int i=0;i<v.size();++i) {
        if (s[i]=='0') seg.modify(1,1,n,v[i].first,v[i].second,0);
        else seg.modify(1,1,n,1,v[i].first-1,0),seg.modify(1,1,n,v[i].second+1,n,0);;
    }
    cout << seg.query(1,1,n) <<endl;

    return 0;
}