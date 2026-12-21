#include<cstdio>
#include<cmath>
#include<algorithm>
#include<cstring>
#include<iostream>
#include<vector>
#include<map>
#include<unordered_map>
#include<unordered_set>
#include<set>
#include<queue>
#include<iomanip>
#include<numeric>
#include<bitset>

using namespace std;

struct LineBreak {} constexpr ln;
ostream& operator<<(ostream& os,LineBreak) {return os << '\n';}
template<typename T> constexpr bool is_sp(const T&) {return 0;}
constexpr bool is_sp(LineBreak) {return 1;}
constexpr bool is_sp(char c) {return (unsigned char)c <= ' ';}
bool is_sp(string_view s) {return all_of(s.begin(),s.end(),[](unsigned char c) {return (unsigned char)c <= ' ';});}
bool is_sp(const char* s) {return s ? is_sp(string_view(s)) : 0;}
template<typename... Args> auto& read(Args&... args) {if constexpr (sizeof...(Args) == 0) return cin;else return (cin >> ... >> args);}
void printg() {cout << '\n';}
template<typename... T> void printg(const T&... a) {bool s = 0;((cout << (s && !is_sp(a) ? " " : "") << a,s = !is_sp(a)),...);}
void fkio(){ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);cout<<fixed<<setprecision(12);}
#ifdef LOCAL
#define ck(...) (cout << "\033[33m[" #__VA_ARGS__ "]: \033[36m",printg(__VA_ARGS__),cout << "\033[0m")
template<typename... Args>
void _cc_impl(const char* expr,const Args&... args){cout << "\033[36m";printg(args...);cout << "\033[0m" << (sizeof...(Args) == 1ll && expr[0] == '"' ? "\n" : "");}
#define cc(...) _cc_impl(#__VA_ARGS__,__VA_ARGS__)
#else
#define ck(...) 42
#define cc(...) 42
#endif

typedef __int128 i128;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef pair<double,double> PDD;
typedef pair<ll,ll> PLL;
typedef pair<PLL,int> PLLI;
typedef pair<PLL,ll> PLLL;
typedef pair<int,ll> PIL;
typedef pair<ll,int> PLI;
typedef pair<PII,int> PIII;

// #define int ll
#define ls (u << 1)
#define rs (u << 1 | 1)

const int N = 510,M = 3200010,mod = 1000000007;
const int INF = 1e9;const ll LLINF = 1e18;

int n,m;
vector<PII> s;

PII get(PII x,PII y)
{
    PII res;
    res.first = max(x.first,y.first);
    res.second = min(x.second,y.second);
    if(res.first > res.second) res = {-2,-2};
    return res;
}

PII del(PII x,PII y)
{
    PII fk = get(x,y);
    if(fk.first != -2)
    {
        if(fk.first == x.first) x.first = fk.second + 1;
        else x.second = fk.first - 1;
    }
    if(x.first > x.second) x = {-2,-2};
    return x;
}

int main()
{
    // freopen("test3.txt","r",stdin);
    // freopen("test3.txt","w",stdout);
    // clock_t st = clock();
    // fkio();
    int TT = 1;
    // read(TT);
    while(TT--)
    {
        read(n);
        m = (n + 1) / 2;
        // int u = 1,v = (n + 1) / 2;
        s.clear();
        for(int u = 1,v = (n + 1) / 2;u <= (n + 1) / 2;u++,v++)
        {
            s.push_back({u,v});
        }
        printg(m,ln);
        for(int i = 0;i < m;i++)
            printg(s[i].first,s[i].second,ln);
        fflush(stdout);
        string str;
        read(str);
        // str = " " + str;
        PII res = {-1,-1};
        for(int i = 0;i < m;i++)
        {
            if(str[i] == '1')
            {
                if(res.first == -1) res = s[i];
                else res = get(res,s[i]);
            }
            else
            {
                if(res.first != -1) res = del(res,s[i]);
            }
        }
        if(n & 1)
        {
            printg(res.second,ln);
        }
        else
        {
            if(res.first != -1) printg(res.second,ln);
            else printg(n,ln);
        }
    }

    // clock_t ed = clock();
    // printg(((double)(ed - st) / CLOCKS_PER_SEC));
    return 0;
}