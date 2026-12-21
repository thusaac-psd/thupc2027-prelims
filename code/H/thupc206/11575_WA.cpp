#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-fhoist-adjacent-loads")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#include<bits/stdc++.h>
#define ll long long
#define db long double
#define pa pair<ll,ll>
#define pa2 pair<int,pair<int,int> >
#define fi first
#define se second 
#define re register
#define p2 (p<<1)
#define p3 ((p<<1)|1)
#define pb emplace_back
#define bc __builtin_popcount
#define suiji mt19937 rd(chrono::steady_clock::now().time_since_epoch().count());
#define N 2000050
using namespace std;

#ifndef __FASTIO
#define __FASTIO
namespace __FastIO {
    static constexpr size_t BUFFER_SIZE = 1 << 16;
    struct InputHelper {
        char buf[BUFFER_SIZE];
        char *end, *cursor;
        bool ok;
        explicit InputHelper() : end(buf + BUFFER_SIZE), cursor(buf + BUFFER_SIZE), ok(true) {}
        static bool is_blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
        static bool is_endline(char c) { return c == '\n' || c == EOF; }
        static InputHelper &get_instance() {
            static InputHelper in;
            return in;
        }
        void next() { cursor++; }
        InputHelper &set_bad() { return ok = false, *this; }
        template<class T, typename BinaryOperation>
        InputHelper &fill_integer(T &res, BinaryOperation op) {
            if (!isdigit(*cursor)) return set_bad();
            res = op(T(0), *cursor - '0');
            size_t len = 1;
            while (isdigit(*(cursor + len))) res = op(res * 10, *(cursor + len++) - '0');
            cursor += len;
            return *this;
        }
        template<size_t BlockSize>
        void reserve() {
            size_t a = end - cursor;
            if (a >= BlockSize) return;
            if (a > 0) memmove(buf, cursor, a);
            cursor = buf;
            size_t b = a + fread(buf + a, 1, BUFFER_SIZE - a, stdin);
            if (b < BUFFER_SIZE) {
                end = buf + b;
                *end = EOF;
            }
        }
        const char &getchar_checked() { return reserve<1>(), *cursor; }
        const char &getchar_unchecked() const { return *cursor; }
        template<class T, typename enable_if<is_same<T, __int128_t>::value | (is_signed<T>::value & is_integral<T>::value)>::type* = nullptr>
        InputHelper &operator>>(T &num) {
            while (is_blank(getchar_checked())) next();
            reserve<40>();
            if (getchar_unchecked() != '-') return fill_integer(num, plus<T>());
            next();
            return fill_integer(num, minus<T>());
        }
        template<class T, typename enable_if<is_same<T, __uint128_t>::value | (is_unsigned<T>::value & is_integral<T>::value)>::type* = nullptr>
        InputHelper &operator>>(T &num) {
            while (is_blank(getchar_checked())) next();
            reserve<40>();
            return fill_integer(num, plus<T>());
        }
        template<class T, typename enable_if<is_same<T, __float128>::value | is_floating_point<T>::value>::type* = nullptr>
        InputHelper &operator>>(T &num) {
            bool neg = false, integer = false, decimal = false;
            while (is_blank(getchar_checked())) next();
            reserve<50>();
            if (getchar_unchecked() == '-') {
                neg = true;
                next();
            }
            if (!isdigit(getchar_unchecked()) && getchar_unchecked() != '.') return set_bad();
            if (isdigit(getchar_unchecked())) {
                integer = true;
                num = getchar_unchecked() - '0';
                while (next(), isdigit(getchar_unchecked())) num = num * 10 + (getchar_unchecked() - '0');
            }
            if (getchar_unchecked() == '.') {
                if (next(), isdigit(getchar_unchecked())) {
                    if (!integer) num = 0;
                    decimal = true;
                    T unit = 0.1;
                    num += unit * (getchar_unchecked() - '0');
                    while (next(), isdigit(getchar_unchecked())) num += (unit *= 0.1) * (getchar_unchecked() - '0');
                }
            }
            if (!integer && !decimal) return set_bad();
            if (neg) num = -num;
            return *this;
        }
        InputHelper &operator>>(char &c) {
            while (is_blank(getchar_checked())) next();
            if (getchar_checked() == EOF) return set_bad();
            c = getchar_checked(), next();
            return *this;
        }
        InputHelper &operator>>(string &s) {
            while (is_blank(getchar_checked())) next();
            if (getchar_checked() == EOF) return set_bad();
            s.clear();
            do {
                s += getchar_checked();
                next();
            } while (!is_blank(getchar_checked()) && getchar_checked() != EOF);
            return *this;
        }
        explicit operator bool() { return ok; }
    };
    struct OutputHelper {
        char buf[BUFFER_SIZE], temp_buf[50];
        char *end, *cursor, *temp_dot, *temp_cursor;
        uint64_t float_reserve, float_ratio;
        explicit OutputHelper() : end(buf + BUFFER_SIZE), cursor(buf), temp_cursor(temp_buf) {
            set_precision(6);
        }
        ~OutputHelper() { flush(); }
        OutputHelper &flush() { return write(), fflush(stdout), *this; }
        static OutputHelper &get_instance() {
            static OutputHelper out;
            return out;
        }
        void set_precision(size_t prec) {
            float_reserve = prec;
            float_ratio = uint64_t(pow(10, prec));
            temp_dot = temp_buf + prec;
        }
        void putchar(const char &c) {
            if (cursor == end) write();
            *cursor++ = c;
        }
        void write() { fwrite(buf, 1, cursor - buf, stdout), cursor = buf; }
        template<size_t BlockSize> void reserve() {
            size_t a = end - cursor;
            if (a >= BlockSize) return;
            write();
        }
        template<class T, typename enable_if<is_same<T, __int128_t>::value | (is_signed<T>::value & is_integral<T>::value)>::type* = nullptr>
        OutputHelper &operator<<(T res) {
            reserve<40>();
            size_t len = 0;
            if (res >= 0) {
                do {
                    *(cursor + len++) = '0' + res % 10;
                    res /= 10;
                } while (res);
            } else {
                putchar('-');
                do {
                    *(cursor + len++) = '0' - res % 10;
                    res /= 10;
                } while (res);
            }
            for (int i = 0, j = len - 1 ; i < j ; ) {
                swap(*(cursor + i++), *(cursor + j--));
            }
            cursor += len;
            return *this;
        }
        template<class T, typename enable_if<is_same<T, __uint128_t>::value | (is_unsigned<T>::value & is_integral<T>::value)>::type* = nullptr>
        OutputHelper &operator<<(T res) {
            reserve<40>();
            size_t len = 0;
            do {
                *(cursor + len++) = '0' + res % 10;
                res /= 10;
            } while (res);
            for (int i = 0, j = len - 1 ; i < j ; ) {
                swap(*(cursor + i++), *(cursor + j--));
            }
            cursor += len;
            return *this;
        }
        template<class T, typename enable_if<is_same<T, __float128>::value | is_floating_point<T>::value>::type* = nullptr>
        OutputHelper &operator<<(T res) {
            if (res < 0) {
                putchar('-');
                return *this << -res;
            }
            res *= float_ratio;
            uint64_t integer = res;
            if (res - integer >= 0.5 - 1e-10) integer++;
            do {
                *temp_cursor++ = '0' + integer % 10;
                integer /= 10;
            } while (integer);
            if (temp_cursor > temp_dot) {
                do {
                    putchar(*--temp_cursor);
                } while (temp_cursor > temp_dot);
                putchar('.');
            } else {
                putchar('0');
                putchar('.');
                for (int i = temp_dot - temp_cursor ; i-- ; ) {
                    putchar('0');
                }
            }
            do {
                putchar(*--temp_cursor);
            } while (temp_cursor > temp_buf);
            return *this;
        }
        OutputHelper &operator<<(const char &res) {
            putchar(res);
            return *this;
        }
        OutputHelper &operator<<(const char *res) {
            while (res && *res) putchar(*res++);
            return *this;
        }
        OutputHelper &operator<<(const string &res) { return *this << res.data(); }
    };
    InputHelper &getline(InputHelper &is, string &s) {
        s.clear();
        if (is.getchar_checked() == EOF) return is.set_bad();
        while (!InputHelper::is_endline(is.getchar_checked())) s += is.getchar_unchecked(), is.next();
        if (is.getchar_unchecked() != EOF) is.next();
        return is;
    }
}
using  __FastIO::getline;
#define cin __FastIO::InputHelper::get_instance()
#define cout __FastIO::OutputHelper::get_instance()
#endif



vector<int>g[N];
ll a[N];
ll yaojia[N],yaojian[N];
void dfsinit(int u,int fa){
    yaojia[u]=yaojian[u]=0;
    ll maxnjia=0,maxnjian=0;
    for(int v:g[u]){
        if(v==fa)continue;
        dfsinit(v,u);
        maxnjia=max(maxnjia,yaojia[v]);
        maxnjian=max(maxnjian,yaojian[v]);
    }
    yaojian[u]=maxnjian;yaojia[u]=maxnjia;
    a[u]-=a[fa];
    if(a[u]<0)yaojian[u]+=-a[u];
    else yaojia[u]+=a[u];
    return;
}
struct node{
  int u,fa;
  ll zengjia,jianshao;
  ll bian(){
    ll ans=0;
    if(a[u]<0){//yaojian;
        ll bunengshao=max(yaojia[u]-jianshao,yaojian[u]-zengjia);
        bunengshao=min(bunengshao,-a[u]);bunengshao=max(bunengshao,0ll);
        ll shao=(-a[u])-bunengshao;
        jianshao+=bunengshao;
        ans+=bunengshao;
        // assert(zengjia>=shao);
        zengjia-=shao;
    }
    else {//yaojia
        ll bunengduo=max(yaojian[u]-zengjia,yaojia[u]-jianshao);
        bunengduo=min(bunengduo,a[u]);bunengduo=max(bunengduo,0ll);
        ll duo=(a[u])-bunengduo;
        zengjia+=bunengduo;
        ans+=bunengduo;
        // assert(jianshao>=duo);
        jianshao-=duo;
    }
    return ans;
  }
};
ll suan(ll mid){
    ll zengjia=mid,jianshao=mid;
    if(a[1]<0)jianshao+=(-a[1]);
    else zengjia+=a[1];
    ll ans=zengjia+jianshao;
    stack<node>st;
    for(int v:g[1]){
        st.push(node{v,1,zengjia,jianshao});
    }
    while(!st.empty()){
        node root=st.top();st.pop();
        int u=root.u,fa=root.fa;
        if(yaojian[u]<=root.zengjia&&yaojia[u]<=root.jianshao){
            continue;
        }
        ans+=root.bian();
        ll zengjia=root.zengjia;
        ll jianshao=root.jianshao;
        for(int v:g[u]){
            if(v==fa)continue;
            st.push(node{v,u,zengjia,jianshao});
        }
    }
    return ans;
}
namespace fib_search {
    ll g(ll mid){return -suan(mid);}
  using u64 = unsigned long long;

  static constexpr int kL = 93;

  u64 f[kL];

  constexpr void fib_search() {
    f[0] = f[1] = 1;
    for (int i = 2; i < kL; ++i) {
      f[i] = f[i - 1] + f[i - 2];
    }
  }
  auto find_max(ll l, ll r) {
    if (r - l <= 2) {
      auto ans = make_pair(g(l), l);
      for (ll i = l + 1; i <= r; ++i) {
        ans = max(ans, make_pair(g(i), i));
      }
      return ans;
    }
    int k = lower_bound(f, f + kL, r - l) - f;
    ll m0 = l + f[k - 2], m1 = l + f[k - 1];
    for (auto v0 = g(m0), v1 = g(m1);;) {
      if (v0 > v1) {
        r = m1;
        if (r - l <= 2) {
          return max(make_pair(g(l), l), make_pair(v0, m0));
        }
        m1 = m0, v1 = v0, --k, v0 = g(m0 = l + f[k - 2]);
      } else {
        l = m0;
        if (r - l <= 2) {
          return max(make_pair(g(r), r), make_pair(v1, m1));
        }
        if (r - l <= f[k - 2]) {
          k -= 2, v0 = g(m0 = l + f[k - 2]);
        } else {
          m0 = m1, v0 = v1, --k, v1 = g(m1 = l + f[k - 1]);
        }
      }
    }
  }
};
void solve(){
    int n;cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfsinit(1,0);
    // for(int i=1;i<=n;i++)cerr<<a[i]<<" ";
    // cerr<<"\n";
    // cerr<<suan(0);
    // return ;
    // for(int i=0;i<=10;i++)cerr<<suan(i)<<" ";
    // cerr<<"\n";
    pa ans=fib_search::find_max(0,1e10);
    cout<<-ans.fi<<"\n";
    return;
}

int main(){
    fib_search::fib_search();
    int T;cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
