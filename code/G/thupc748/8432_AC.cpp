#include<bits/stdc++.h>
#include<bits/extc++.h>
#include <ext/rope>
#define IOS std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::cout.tie(nullptr);
#define all(x) (x).begin(),(x).end()
#define quchong(x) (x).erase(unique(all(x)),(x).end())
#define Yes(x,y) cout<<((x)?"Yes":"No")<<y
#define yes(x,y) cout<<((x)?"yes":"no")<<y
#define YES(x,y) cout<<((x)?"YES":"NO")<<y
#define ls ((u)<<1)
#define rs ((u)<<1|1)
#define mid (((l)+(r))>>1)
#define lowbit(x) ((x)&(-(x)))
#define itn int
#define asn ans
#define reisze resize
#define pdd pair<ld,ld>
#define pll pair<LL,LL>
#define pii pair<int,int>
#define tll tuple<LL,LL,LL>
#define tii tuple<int,int,int>
#define plll pair<LLL,LLL>
#define ULL unsigned long long
#define LL __int128
#define LLL __int128
#define ld long double
#define ui64 uint64_t
#define ui32 uint32_t
using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;
template<typename T>
using RBTree = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
istream& operator>>(istream& is, __int128& value) {
    value = 0;
    bool negative = false;
    char ch;
    is >> ch;
    while (isspace(ch)) is >> ch;
    if (ch == '-') {
        negative = true;
        is >> ch;
    } else if (ch == '+') {
        is >> ch;
    }
    while (isdigit(ch)) {
        value = value * 10 + (ch - '0');
        if (!is.get(ch)) break;
    }
    if (is && !isdigit(ch)) is.putback(ch);
    if (negative) value = -value;
    return is;
}
ostream& operator<<(ostream& os, __int128 value) {
    if (value == 0) return os << '0';
    if (value < 0) {
        os << '-';
        value = -value;
    }
    char buffer[40]; // 足够容纳 __int128 的十进制表示
    int i = 0;
    while (value > 0) {
        buffer[i++] = '0' + value % 10;
        value /= 10;
    }
    while (i--) os << buffer[i];
    return os;
}
template<typename T>
T fang(const T& a){
    return a*a;
}
template<typename T,typename Q>
bool chmax(T& u1,T& u2,const Q& v){
    if(v>u1) { u2 = u1, u1 = v;return true;}
    if(v>u2){u2=v;return true;}
    return false;
}
template<typename T,typename Q>
bool chmin(T& u1,T& u2,const Q& v){
    if(v<u1) { u2 = u1, u1 = v;return true;}
    if(v<u2){u2=v;return true;}
    return false;
}
template<typename T,typename Q>
bool chmin(T& a,const Q& b){
    return a > b && (a = b, true);
}
template<typename T,typename Q>
bool chmax(T& a,const Q& b){
    return a<b&&(a=b,true);
}
template<typename t1,typename t2>
istream& operator>>(istream& in,pair<t1,t2>& pa){
    in>>pa.first>>pa.second;
    return in;
}
template<typename t1,typename t2>
ostream& operator<<(ostream& out,const pair<t1,t2>& pa){
    out<<pa.first<<' '<<pa.second;
    return out;
}
template<typename T>
istream& operator>>(istream& in,vector<T>& arr){
    for(auto& v:arr)in>>v;
    return in;
}
template<typename T>
ostream& operator<<(ostream& out,const vector<T>& arr){
    for(const auto& v:arr)out<<v<<' ';
    return out;
}
template<typename T,int C>
istream& operator>>(istream& in,array<T,C>& arr) {
    for(auto& v:arr)in>>v;
    return in;
}
template<typename T,int C>
ostream& operator<<(ostream& out,const array<T,C>& arr) {
    for(const auto& v:arr)out<<v<<' ';
    return out;
}
template<typename... T>
istream& operator>>(istream& in,tuple<T...>& arr){
    apply([&](auto&... x){
        ((in>>x),...);
    },arr);
    return in;
}
template<typename... T>
ostream& operator<<(ostream& out,const tuple<T...>& arr){
    apply([&](const auto&... x){
        ((out<<x<<' '),...);
    },arr);
    return out;
}
pair<vector<vector<int>>,vector<int>> ReadTree(int n,int root) {
    vector<vector<int>> G(n+1);
    for (int i=0;i<n-1;i++) {
        int u,v;
        cin>>u>>v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    pair<vector<vector<int>>,vector<int>> res;
    auto& [son,fa]=res;
    son.resize(n+1);
    fa.resize(n+1);
    function<void(int,int)> dfs=[&](int x,int f)->void {
        fa[x]=f;
        for (int ne:G[x]) {
            if (ne==f)continue;
            son[x].emplace_back(ne);
            dfs(ne,x);
        }
    };
    dfs(root,0);
    return res;
}
template<typename T>
void CLE(vector<T>& a){
    a.clear();
    a.shrink_to_fit();
}
void time_stamp(){
    cerr<<clock()*1000.0/CLOCKS_PER_SEC<<" ms"<<endl;
}
template<typename T>
T rand(T l,T r){
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<T>(l, r)(rng);
}
const ld eps=1e-14;
const int NN=2e6+5;
const int SIZ=1e7;
const LL inf=1e17;
vector<bool> BFS(vector<int> S,vector<vector<int>> G,int n) {
    queue<int> q;
    vector<bool> has(n+1);
    for (int s:S) {
        q.push(s);
        has[s]=true;
    }
    while (!q.empty()) {
        int x=q.front();q.pop();
        has[x]=true;
        for (int ne:G[x]) {
            if (has[ne])continue;
            q.push(ne);
            has[ne]=true;
        }
    }
    return has;
}
void solve(){
    int n,m;
    cin>>n>>m;
    vector<vector<pii>> G(n+2);
    for (int i=0;i<m;i++) {
        int x,y,w;
        cin>>x>>y>>w;
        G[x].emplace_back(y,w);
    }
    int s,l;
    cin>>s>>l;
    vector<int> T(l);
    cin>>T;
    for (int t:T)G[t].emplace_back(n+1,inf);
    vector<vector<int>> G1(n+2),G2(n+2);
    for (int i=1;i<=n+1;i++)for (auto [j,w]:G[i]) {
        G1[i].emplace_back(j);
        G2[j].emplace_back(i);
    }
    auto H1=BFS({s},G1,n+1);
    auto H2=BFS({n+1},G2,n+1);
    vector<array<LL,3>> W;
    for (int i=1;i<=n+1;i++) {
        for (auto [j,w]:G[i]) {
            if (H1[i]&&H2[i]&&H1[j]&&H2[j])W.push_back({i,j,w});
        }
    }
    vector<int> fa(n+2);
    iota(all(fa),0);
    auto find=[&](int x)->int {
        while (x^fa[x])x=fa[x]=fa[fa[x]];
        return x;
    };
    auto merge=[&](int x,int y)->void {
        x=find(x);y=find(y);
        if (x==y)return;
        fa[x]=y;
    };
    sort(all(W),[](array<LL,3> a,array<LL,3> b) {
        return a[2]>b[2];
    });
    LL SUM=0;
    for (auto [a,b,c]:W)SUM+=c;
    for (auto [x,y,w]:W) {
        if (find(x)==find(y))continue;
        SUM-=w;
        merge(x,y);
    }
    cout<<SUM;
}
signed main(){
    IOS;
    int _=1;
    while (_--)solve();
}
