#include <bits/stdc++.h>
#include <bits/extc++.h>
#include <cassert>
using namespace std;
bool ST;
namespace fastio
{
    constexpr int bufl=1<<20;
    constexpr double base1[16]={1,1e-1,1e-2,1e-3,1e-4,1e-5,1e-6,1e-7,1e-8,1e-9,1e-10,1e-11,1e-12,1e-13,1e-14,1e-15};
    constexpr double base2[16]={1,1e1,1e2,1e3,1e4,1e5,1e6,1e7,1e8,1e9,1e10,1e11,1e12,1e13,1e14,1e15};
    struct IN{
        FILE *IT;char ibuf[bufl],*is=ibuf,*it=ibuf;
        IN(){IT=stdin;}IN(char *a){IT=fopen(a,"r");}
        inline char getChar(){if(is==it){it=(is=ibuf)+fread(ibuf,1,bufl,IT);if(is==it)return EOF;}return *is++;}
        template<typename Temp>inline void getInt(Temp &a){a=0;int b=0,c=getChar();while(c<48||c>57)b^=(c==45),c=getChar();while(c>=48&&c<=57)a=(a<<1)+(a<<3)+c-48,c=getChar();if(b)a=-a;}
        template<typename Temp>inline void getuInt(Temp &a){a=0;int c=getChar();while(c<48||c>57)c=getChar();while(c>=48&&c<=57)a=(a<<1)+(a<<3)+c-48,c=getChar();}
        template<typename Temp>inline void getDouble(Temp &a){a=0;int b=0,c=getChar(),d=0;__int128 e=0,f=0;while(c<48||c>57)b^=(c==45),c=getChar();while(c>=48&&c<=57)e=(e<<1)+(e<<3)+c-48,c=getChar();if(c==46){c=getChar();while(c>=48&&c<=57)d++,f=(f<<1)+(f<<3)+c-48,c=getChar();}a=e+base1[d]*f;if(b)a=-a;}
        IN& operator>>(char &a){do{a=getChar();}while(a<=32);return *this;}
        IN& operator>>(char *a){do{*a=getChar();}while(*a<=32);while(*a>32)*++a=getChar();*a=0;return *this;}
        IN& operator>>(string &a){a.clear();char b=getChar();while(b<=32)b=getChar();while(b>32)a+=b,b=getChar();return *this;}
        IN& operator>>(int &a){getInt(a);return *this;}
        IN& operator>>(long long &a){getInt(a);return *this;}
        IN& operator>>(unsigned int &a){getuInt(a);return *this;}
        IN& operator>>(unsigned long long &a){getuInt(a);return *this;}
        IN& operator>>(__int128 &a){getInt(a);return *this;}
        IN& operator>>(float &a){getDouble(a);return *this;}
        IN& operator>>(double &a){getDouble(a);return *this;}
        IN& operator>>(long double &a){getDouble(a);return *this;}
    };
    struct OUT{
        FILE *IT;char obuf[bufl],*os=obuf,*ot=obuf+bufl;int Eps;long double Acc;
        OUT(){IT=stdout,Eps=6,Acc=5e-7;}OUT(char *a){IT=fopen(a,"w"),Eps=6,Acc=5e-7;}
        inline void ChangEps(int x=6){Eps=x;Acc=5*base1[x+1];}
        inline void flush(){fwrite(obuf,1,os-obuf,IT);os=obuf;}
        inline void putChar(int a){*os++=a;if(os==ot)flush();}
        template<typename Temp>inline void putInt(Temp a){if(a<0){putChar(45);a=-a;}if(a<10){putChar(a+48);return;}putInt(a/10);putChar(a%10+48);}
        template<typename Temp>inline void putuInt(Temp a){if(a<10){putChar(a+48);return;}putInt(a/10);putChar(a%10+48);}
        template<typename Temp>inline void putLeading(Temp a,int b){if(!b)return;putLeading(a/10,b-1);putChar(a%10+48);}
        template<typename Temp>inline void putDouble(Temp a){if(a<0){putChar(45);a=-a;}__int128 b=a+Acc;putInt(b);a-=b;a*=base2[Eps];b=a;putChar(46);putLeading(b,Eps);}
        OUT& operator<<(char a){putChar(a);return *this;}
        OUT& operator<<(char *a){while(*a)putChar(*a++);return *this;}
        OUT& operator<<(string a){for(auto c:a)putChar(c);return *this;}
        OUT& operator<<(int a){putInt(a);return *this;}
        OUT& operator<<(long long a){putInt(a);return *this;}
        OUT& operator<<(unsigned int a){putuInt(a);return *this;}
        OUT& operator<<(unsigned long long a){putuInt(a);return *this;}
        OUT& operator<<(__int128 a){putInt(a);return *this;}
        OUT& operator<<(float a){putDouble(a);return *this;}
        OUT& operator<<(double a){putDouble(a);return *this;}
        OUT& operator<<(long double a){putDouble(a);return *this;}
        ~OUT(){flush();}
    };
}
using fastio::IN;
using fastio::OUT;
IN fin;
OUT fout;
typedef long long ll;
typedef unsigned long long ull;
typedef vector<int> vec;
constexpr int N = 2000005, mod = 1e9 + 7;
inline void upd(int &x, int y) {
    unsigned t = x + y;
    x = min(t, t - mod);
}
int n, a[N];
vec adj[N];
ll res;
ll f[N], g[N];
void dfs(int p, int fa) {
    f[p] = g[p] = 0;
    vector<ll> af, ag;
    for (int v : adj[p]) {
        if (v == fa)
            continue;
        dfs(v, p);
        af.emplace_back(f[v]), ag.emplace_back(g[v]);
    }
    if (!af.size()) {
        f[p] = max(0, -a[p]);
        g[p] = max(0, a[p]);
        return ;
    }
    sort(af.begin(), af.end(), greater<ll>());
    sort(ag.begin(), ag.end(), greater<ll>());
    f[p] = (af.size() > 1 ? af[1] : 0);
    g[p] = (ag.size() > 1 ? ag[1] : 0);
    ll lf = af[0] - f[p], lg = ag[0] - g[p];
    ll ta = a[p] + f[p] - g[p];
    if (ta < 0) {
        res += max(0ll, lf - -ta) + lg;
        f[p] += -ta;
    } else {
        res += lf + max(0ll, lg - ta);
        g[p] += ta;
    }
    // cerr << p << ' ' << f[p] << ',' << g[p] << "??\n";
}
void work() {
    fin >> n;
    for (int i = 1; i <= n; i++) {
        fin >> a[i];
        adj[i].clear();
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        fin >> u >> v;
        adj[u].emplace_back(v), adj[v].emplace_back(u);
    }
    res = 0;
    dfs(1, 0);
    res += f[1] + g[1];
    fout << res << '\n';
    // ll tmp = res;
    // cerr << res << ":\n";
    // for (int i = 1; i <= n; i++) {
    //     res = 0;
    //     dfs(i, 0);
    //     res += f[i] + g[i];
    //     cerr << i << ' ' << res << '\n';
    //     assert(tmp == res);
    // }
}
bool ED;
int main() {
    int T = 1;
    fin >> T;
    while (T--)
        work();
    return 0;
}