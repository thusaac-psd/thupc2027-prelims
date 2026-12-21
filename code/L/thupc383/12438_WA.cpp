// I often find myself reminiscing about the past.
// Moments of life freeze in my mind.
// I cut, fold, and curl the time behind me, kneading it into the white clouds drifting across the sky.
// Even clouds have their distinctions: cumulus clouds are heavy, while cirrus clouds are ethereal.
// The moments in life that strike me with awe pass through my thoughts and remain unforgettable forever, while the more ordinary, everyday memories leave behind only fragments under the erosion of time.
// Reminiscence is like entering a dream—too clear, and it cannot delight my imagination; too vague, and it sinks into nothingness.
// Only the mist-shrouded mountains and rivers, the veiled woman—that perfect haziness—can satisfy my longing for beauty.
// Reminiscence always wraps me, unbidden, in the yellowed pages of the past.
// Friends parted and reunited, streets demolished and rebuilt—each clue helps me set out from a specific moment and sail upstream against the river of time.
// The days gone by cannot be relived; I am merely a passerby.
// Yet I still long to leave myself moments of leisure on every journey into memory—to pause before a scene, to gaze across the haze of years at my former self, and to savor as much sweetness as I can.
// If beautiful times once flowed through my body, I am already content.
// The past has solidified.
// I carry my memories forward, but I often neglect to tend to them, and so the memories themselves keep changing their forms.
// This brings a certain challenge to my journeys of recollection.
// Where should I linger? I ask myself.

#include <bits/stdc++.h>
#define LOCAL

namespace ly {
    // 苦情巨树啊
    // 你听见了吗
    // 如果我也已经爱上了他
    // 我愿意用我们相识的一点一滴以及我的全部妖力来起誓
    // 让我们来生相见吧
    namespace IO {
        #ifndef LOCAL
            constexpr auto maxn = 1 << 21;
            char in[maxn], out[maxn], *p1 = in, *p2 = in, *p3 = out;
            #define getchar() (p1 == p2 && (p2 = (p1 = in) + fread(in, 1, maxn, stdin), p1 == p2) ? EOF : *p1++)
            #define flush() (fwrite(out, 1, p3 - out, stdout))
            #define putchar(x) (p3 == out + maxn && (flush(), p3 = out), *p3++ = (x))
            class Flush{ public: ~Flush(){ flush(); } } _;
        #endif
        namespace usr {
            template <typename type>
            inline type read(type &x){
                x = 0; bool flag(0); char ch = getchar();
                while(!isdigit(ch)) flag ^= ch == '-', ch = getchar();
                while(isdigit(ch)) x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
                return flag ? x = -x : x;
            }
            template <typename type>
            inline void write(type x){
                x < 0 ? x = -x, putchar('-') : 0;
                static short Stack[50], top(0);
                do Stack[++top] = x % 10, x /= 10; while(x);
                while(top) putchar(Stack[top--] | 48);
            }
            inline char read(char &x){
                do x = getchar(); while(isspace(x));
                return x;
            }
            inline char write(const char &x){
                return putchar(x);
            }
            inline void read(char *x){
                static char ch;
                read(ch);
                do *(x++) = ch; while(!isspace(ch = getchar()) && ~ch);
            }
            template <typename type> inline void write(type *x){
                while(*x) putchar(*(x++));
            }
            inline void read(std::string &x){
                static char ch; read(ch), x.clear();
                do x += ch; while(!isspace(ch = getchar()) && ~ch);
            }
            inline void write(const std::string &x){
                for(int i = 0, len = x.length(); i < len; ++i) putchar(x[i]);
            }
            template <typename type, typename...T> inline void read(type &x, T&...y){
                read(x), read(y...);
            }
            template <typename type, typename...T>
            inline void write(const type &x, const T&...y){
                write(x), putchar(' '), write(y...), sizeof...(y) ^ 1 ? 0 : putchar('\n');
            }
            template <typename type>
            inline void put(const type &x, bool flag = 0){
                write(x), flag ? putchar('\n') : putchar(' ');
            }
        }
        #ifndef LOCAL
            #undef getchar
            #undef flush
            #undef putchar
        #endif
    } using namespace IO::usr;
} using namespace ly::IO::usr;

#define FILE
#define IOS() std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0)
#define mp std::make_pair
#define re register
using ll = long long;
using ull = unsigned long long;
using ld = double;
#define int long long
using pii = std::pair <int, int>;

constexpr int N = 2e3 + 5, mod = 1e9 + 7;
std::basic_string <int> G[N];
int n, k, a[N], dis[N];
void dfs(int u, int fa){
    for(auto v : G[u]){
        if(v == fa) continue;
        dis[v] = dis[u] + 1;
        dfs(v, u);
    }
}
int ord[N], tot, fa[N], dep[N];
void dfs1(int u, int pa){
    ord[++tot] = u;
    for(auto v : G[u]){
        if(v == pa) continue;
        fa[v] = pa, dep[v] = dep[u] + 1;
        dfs1(v, u);
    }
}
int pth[N], bc[N], c, h;
void dfs2(int u, int pa, int d, int x){
    ord[++tot] = u;
    if(d >= c && a[u] - d == a[x] - c){
        if(d != c || u > x){
            ++bc[pth[d - h + 1]];
        }
    }
    for(auto v : G[u]){
        if(v == pa) continue;
        dfs2(v, u, d + 1, x);
    }
}

inline void solve(){
    read(n, k);
    for(int i = 1; i < n; ++i){
        int u, v;
        read(u, v);
        G[u] += v, G[v] += u;
    }
    for(int i = 1; i <= n; ++i) read(a[i]);
    int ans = n;
    if(k > 0 || (k < 0 && ((-k) & 1))){
        for(int i = 1; i <= n; ++i){
            for(int i = 1; i <= n; ++i) dis[i] = 0;
            dfs(i, 0);
            for(int j = i + 1; j <= n; ++j) if(std::abs(a[i] - a[j]) == dis[j] + k) ++ans;
            ans %= mod;
        }
        put(ans, 1);
        return ;
    } else if(k == 0){
        for(int i = 1; i <= n; ++i){
            for(int i = 1; i <= n; ++i) fa[i] = dep[i] = 0;
            tot = 0;
            dfs1(i, 0);
            std::basic_string <int> flg(n + 1, 0);
            for(int j = 1; j <= n; ++j) flg[i] = (i != j && a[j] - dep[j] == a[i]);
            std::basic_string <int> cnt(n + 1, 0);
            for(int i = n; i >= 1; --i){
                int u = ord[i], sum = 0;
                for(auto v : G[u]){
                    if(fa[v] == u) continue;
                    sum = (sum + cnt[v]) % mod;
                }
                cnt[u] = ((flg[u] ? (1 + sum) % mod : 0) + sum) % mod;
            }
            ans = (ans + cnt[i]) % mod;
        }
        put(ans, 1);
        return ;
    } else {
        if(-k > n - 1){
            put(ans, 1);
            return ;
        }
        c = -k, h = c >> 1;
        std::basic_string <int> inv(n + 2, 1);
        for(int i = 2; i <= n + 1; ++i) inv[i] = mod - (mod / i) * inv[mod % i] % mod;
        for(int i = 1; i <= n; ++i){
            for(int i = 1; i <= n; ++i) fa[i] = pth[i] = bc[i] = 0;
            tot = 0;
            dfs2(i, 0, 0, i);
            std::basic_string <int> f(n + 1, 0), sub(n + 1, 0);
            for(int i = n; i >= 1; --i){
                int u = ord[i], p = 1;
                for(auto v : G[u]){
                    if(fa[v] == u){
                        p = p * (bc[v] + 1) % mod;
                    }
                }
                int val = (p - 1 + mod) % mod;
                for(auto v : G[u]){
                    if(fa[v] == u){
                        int x = p * inv[bc[v] + 1] % mod, y = (x - 1 + mod) % mod;
                        val = (val + sub[v] * y % mod) % mod;
                    }
                }
                sub[u] = f[u] = val;
                for(auto v : G[u]){
                    if(fa[v] == u){
                        sub[u] = (sub[u] + sub[v]) % mod;
                    }
                }
            }
            ans = (ans + sub[i]) % mod;
        }
        put(ans, 1);
        return ;
    }
}
signed main(){
    #ifndef FILE
        freopen(".in", "r", stdin);
        freopen(".out", "w", stdout);
    #endif
    int t;
    read(t);
    while(t--) solve();
    return 0;
}

// 阿乌拉,投降吧
// ......
// 阿乌拉,站在你面前的是活了上千年的魔法使