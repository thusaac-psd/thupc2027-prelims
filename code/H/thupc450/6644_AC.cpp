#include<bits/stdc++.h>
bool Mbg;
using namespace std;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(vec) (int)((vec).size())
#define all(vec) (vec).begin(),(vec).end()
#define pii pair<int,int>
#define x first
#define y second
#define mp make_pair
#define exc(expr) if(expr)continue;
#define stop(expr) if(expr)break;
#define ret(expr) if(expr)return;
#define deb(var) std::cerr<<#var<<'='<<(var)<<"; "
#define debl(var) std::cerr<<#var<<'='<<(var)<<";\n"
#define debs(...) std::cerr << "(" << #__VA_ARGS__ << ")=(", deb_out(__VA_ARGS__)
void deb_out() { cerr<<");\n"; }
template <typename H>void deb_out(H h) { std::cerr << h << ");\n"; }
template <typename H, typename...T>void deb_out(H h, T... t){ std::cerr << h << ","; deb_out(t...); }
template<typename T>std::ostream& operator <<(std::ostream& os,const vector<T>& arr){
    if(arr.empty())return os;
    os<<arr[0];
    for(int i=1;i<arr.size();i++)os<<' '<<arr[i];
    return os;
}
#define ins insert
#define era erase
#define lb lower_bound
#define ub upper_bound
#define int long long
#define INF (long long)(1.1004e18)
template<typename T>bool Min(T &x,const T &y){return x>y?x=y,1:0;}
template<typename T>bool Max(T &x,const T &y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,const int &y){x=x+y<mod?x+y:x+y-mod;}
void Dec(int &x,const int &y){x=x>=y?x-y:x-y+mod;}
int fpm(int x,int y){
    int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*x*ans%mod;return ans;
}
int Inv(int x){ return fpm(x,mod-2); }

int n,a[2000010];
vec<int> g[2000010];
int f[2000010],diam;
void dfs(int u,int fa){
    vec<int> S;
    for(auto v:g[u]){
        exc(v==fa);
        dfs(v,u);
        S.eb(f[v]+abs(a[u]-a[v]));
    }
    S.eb(abs(a[u]));
    sort(all(S),greater<int>());
    f[u]=S[0];
    Max(diam,2*abs(a[u]));
    if(S.size()>=2)Max(diam,S[0]+S[1]);
}
void work(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].eb(v),g[v].eb(u);
    }
    diam=0;
    dfs(1,0);
    cout<<diam/2<<"\n";
}
bool Med;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;cin>>T;while(T--)work();
    // cerr<<"Time: "<<clock()<<" ms;\n";
    // cerr<<"Memory: "<<abs(&Med-&Mbg)/1024.0/1024.0<<" MiB.\n";
}
/*
- CONTINUE, NON-STOPPING, FOR THE FAITH
- START TYPING IF YOU DON'T KNOW WHAT TO DO
- STOP TYPING IF YOU DON'T KNOW WHAT YOU'RE DOING
*/