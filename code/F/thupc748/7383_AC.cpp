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
#define LL long long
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

void solve(){
    int n;
    cin>>n;
    vector<LL> A(n);
    cin>>A;
    LL S=accumulate(all(A),0ll);
    int n2=0,n3=0;
    while (S%2==0)n2++,S/=2;
    while (S%3==0)n3++,S/=3;
    vector<vector<int>> od(n2+1,vector<int>(n3+1));
    vector<vector<vector<int>>> ARR(n2+1,vector<vector<int>>(n3+1));
    int nid=0;
    for (LL v:A) {
        if (v%S) {
            cout<<"NO\n";
            return;
        }
        int i2=0,i3=0;
        while (v%2==0)i2++,v/=2;
        while (v%3==0)i3++,v/=3;
        od[i2][i3]++;
        ARR[i2][i3].emplace_back(++nid);
    }
    vector<vector<int>> dp(n2+1,vector<int>(n3+1));
    dp[n2][n3]=1;
    vector<pair<int,pii>> ans;
    for (int i=n2;~i;i--) {
        for (int j=0;j<n3;j++) {
            int opnum=od[i][j]-dp[i][j];
            chmax(opnum,0);
            opnum=(opnum+2)/3;
            dp[i][j]+=3*opnum;
            dp[i][j+1]-=opnum;
        }
        for (int j=0;j<=n3;j++) {
            int opnum=dp[i][j]-od[i][j];
            chmax(opnum,0);
            dp[i][j]-=opnum;
            if (opnum&&i==0) {
                cout<<"NO\n";
                return;
            }
            if (opnum)dp[i-1][j]+=2*opnum;
        }
    }
    if (dp!=od) {
        cout<<"NO\n";
        return;
    }
    for (auto& arr:dp)fill(all(arr),0);
    dp[n2][n3]=1;
    for (int i=n2;~i;i--) {
        vector<pair<int,pii>> TP;
        for (int j=0;j<n3;j++) {
            while (dp[i][j]<od[i][j]) {
                dp[i][j]+=3;
                dp[i][j+1]--;
                TP.emplace_back(3,pii{i,j});
            }
        }
        reverse(all(TP));
        ans.insert(ans.end(),all(TP));
        for (int j=0;j<=n3;j++) {
            while (dp[i][j]>od[i][j]) {
                dp[i][j]--;
                if (i>0)dp[i-1][j]+=2,ans.emplace_back(2,pii{i-1,j});
            }
        }
    }
    cout<<"YES\n";
    reverse(all(ans));
    cout<<ans.size()<<'\n';
    for (auto [d,_]:ans) {
        auto [i,j]=_;
        cout<<d<<' ';
        int mn=1e9;
        for (int u=0;u<d;u++){
            cout<<ARR[i][j].back()<<' ';
            chmin(mn,ARR[i][j].back());
            ARR[i][j].pop_back();
        }
        cout<<'\n';
        if (d==2)ARR[i+1][j].emplace_back(mn);
        else ARR[i][j+1].emplace_back(mn);
    }
}
signed main(){
    IOS;
    int _;
    cin>>_;
    while (_--)solve();
}
