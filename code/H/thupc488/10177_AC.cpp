#include <bits/stdc++.h>
namespace fast_io
{
    template <size_t... Ints>
    struct index_sequence
    {
        using type = index_sequence;
        using value_type = size_t;
        static std::size_t size() { return sizeof...(Ints); }
    };
    template <class Sequence1, class Sequence2>
    struct merge_and_renumber;
    template <size_t... I1, size_t... I2>
    struct merge_and_renumber<index_sequence<I1...>, index_sequence<I2...>> : index_sequence<I1..., (sizeof...(I1) + I2)...>
    {
    };
    template <size_t N>
    struct make_index_sequence : merge_and_renumber<typename make_index_sequence<N / 2>::type, typename make_index_sequence<N - N / 2>::type>
    {
    };
    template <>
    struct make_index_sequence<0> : index_sequence<>
    {
    };
    template <>
    struct make_index_sequence<1> : index_sequence<0>
    {
    };
    template <typename Func, typename Tuple, std::size_t... index>
    auto apply_helper(Func &&func, Tuple &&tuple, index_sequence<index...>) -> decltype(func(std::get<index>(std::forward<Tuple>(tuple))...)) { return func(std::get<index>(std::forward<Tuple>(tuple))...); }
    template <typename Func, typename Tuple>
    auto apply(Func &&func, Tuple &&tuple) -> decltype(apply_helper(std::forward<Func>(func), std::forward<Tuple>(tuple), make_index_sequence<std::tuple_size<typename std::decay<Tuple>::type>::value>{})) { return apply_helper(std::forward<Func>(func), std::forward<Tuple>(tuple), make_index_sequence<std::tuple_size<typename std::decay<Tuple>::type>::value>{}); }
    namespace type_traits
    {
        template <class Tp>
        constexpr bool is_char_v = std::is_same<Tp, char>::value || std::is_same<Tp, signed char>::value || std::is_same<Tp, unsigned char>::value;
        template <class Tp>
        constexpr bool is_int_v = (std::is_integral<Tp>::value && std::is_signed<Tp>::value && !is_char_v<Tp>) || std::is_same<Tp, __int128_t>::value;
        template <class Tp>
        constexpr bool is_uint_v = (std::is_integral<Tp>::value && std::is_unsigned<Tp>::value && !is_char_v<Tp>) || std::is_same<Tp, __uint128_t>::value;
        template <class Tp>
        using make_uint_t = typename std::conditional_t<(std::is_same<Tp, __int128_t>::value || std::is_same<Tp, __uint128_t>::value), std::common_type<__uint128_t>, typename std::conditional_t<std::is_signed<Tp>::value, std::make_unsigned<Tp>, std::common_type<Tp>>>::type;
    }
    template <size_t BUFFER_SIZE>
    class FastIn
    {
        using self = FastIn<BUFFER_SIZE>;

    protected:
        char buffer_[BUFFER_SIZE], *now_ = buffer_, *end_ = buffer_;
        FILE *file_;

    public:
        explicit FastIn(FILE *file = stdin) : file_(file) {}
        char fetch() { return now_ == end_ && (end_ = (now_ = buffer_) + fread(buffer_, 1, BUFFER_SIZE, file_), now_ == end_) ? EOF : *(now_)++; }
        char visit() { return now_ == end_ && (end_ = (now_ = buffer_) + fread(buffer_, 1, BUFFER_SIZE, file_), now_ == end_) ? EOF : *(now_); }
        void set_file(FILE *file)
        {
            file_ = file;
            now_ = end_ = buffer_;
        }
        bool iseof() { return visit() == EOF; }
        template <class Tp, std::enable_if_t<type_traits::is_int_v<Tp>> * = nullptr>
        self &read(Tp &n)
        {
            bool is_neg = false;
            char ch = fetch();
            while (!isdigit(ch))
            {
                is_neg |= ch == '-';
                ch = fetch();
            }
            n = 0;
            while (isdigit(ch))
            {
                (n *= 10) += ch & 0x0f;
                ch = fetch();
            }
            if (is_neg)
                n = -n;
            return *this;
        }
        template <class Tp, std::enable_if_t<type_traits::is_uint_v<Tp>> * = nullptr>
        self &read(Tp &n)
        {
            char ch = fetch();
            while (!isdigit(ch))
                ch = fetch();
            n = 0;
            while (isdigit(ch))
            {
                (n *= 10) += ch & 0x0f;
                ch = fetch();
            }
            return *this;
        }
        template <class Tp, std::enable_if_t<type_traits::is_char_v<Tp>> * = nullptr>
        self &read(Tp &n)
        {
            while (!isgraph(n = fetch()))
                ;
            return *this;
        }
        self &read(char *n)
        {
            char *n_ = n;
            while (!isgraph(*n_ = fetch()))
                ;
            while (isgraph(*(++n_) = fetch()))
                ;
            *n_ = '\0';
            return *this;
        }
        self &read(std::string &n)
        {
            n.clear();
            char n_;
            while (!isgraph(n_ = fetch()))
                ;
            n.push_back(n_);
            while (isgraph(n_ = fetch()))
                n.push_back(n_);
            return *this;
        }
        template <class Tp, class Up>
        self &read(std::pair<Tp, Up> &p) { return read(p.first).read(p.second); }
        template <typename... Ts>
        self &read(std::tuple<Ts...> &p)
        {
            apply([&](Ts &...targs)
                                                                                                             { ((read(targs)), ...); }, p);
            return *this;
        }
        self &getline(char *n)
        {
            char *n_ = n;
            while (!isprint(*n_ = fetch()))
                ;
            while (isprint(*(++n_) = fetch()))
                ;
            *n_ = '\0';
            return *this;
        }
        self &getline(std::string &n)
        {
            char n_;
            while (!isprint(n_ = fetch()))
                ;
            n.push_back(n_);
            while (isprint(n_ = fetch()))
                n.push_back(n_);
            return *this;
        }
        template <class Tp, std::enable_if_t<type_traits::is_char_v<Tp>> * = nullptr>
        self &strict_read(Tp &n)
        {
            n = fetch();
            return *this;
        }
        template <class Tp>
        self &operator>>(Tp &val) { return read(val); }
    };
    template <size_t BUFFER_SIZE, size_t INT_BUFFER_SIZE>
    class FastOut
    {
        using self = FastOut<BUFFER_SIZE, INT_BUFFER_SIZE>;

    private:
        char int_buffer_[INT_BUFFER_SIZE], *now_ib_ = int_buffer_;

    protected:
        FILE *file_;
        char *now_, buffer_[BUFFER_SIZE];
        const char *const end_ = buffer_ + BUFFER_SIZE;

    public:
        explicit FastOut(FILE *file = stdout) : file_(file), now_(buffer_) {}
        self &operator=(const self &rhs)
        {
            file_ = rhs.file_;
            now_ = buffer_ + (rhs.now_ - rhs.buffer_);
            memcpy(buffer_, rhs.buffer_, sizeof(*buffer_) * (rhs.now_ - rhs.buffer_));
            return *this;
        }
        FastOut(const self &rhs) { *this = rhs; }
        ~FastOut() { flush(); }
        void flush()
        {
            fwrite(buffer_, 1, now_ - buffer_, file_);
            now_ = buffer_;
        }
        void rebind(FILE *file) { file_ = file; }
        template <class Tp, std::enable_if_t<type_traits::is_char_v<Tp>> * = nullptr>
        self &write(const Tp &n)
        {
            if (now_ == end_)
                flush();
            *(now_++) = n;
            return *this;
        }
        self &write(const char *n)
        {
            size_t len = strlen(n), l_;
            const char *n_ = n;
            while (now_ + len >= end_)
            {
                l_ = end_ - now_;
                memcpy(now_, n_, l_);
                now_ += l_;
                n_ += l_;
                len -= l_;
                flush();
            }
            memcpy(now_, n_, len);
            now_ += len;
            return *this;
        }
        template <class Tp, std::enable_if_t<type_traits::is_int_v<Tp>> * = nullptr>
        self &write(Tp n)
        {
            if (n < 0)
            {
                write('-');
                n = -n;
            }
            return write(static_cast<typename type_traits::make_uint_t<Tp>>(n));
        }
        template <class Tp, std::enable_if_t<type_traits::is_uint_v<Tp>> * = nullptr>
        self &write(Tp n)
        {
            now_ib_ = int_buffer_ + INT_BUFFER_SIZE - 1;
            do
            {
                *(--(now_ib_)) = char(n % 10) | '0';
            } while (n /= 10);
            return write(now_ib_);
        }
        self &write(const std::string &str) { return write(str.c_str()); }
        template <class Tp, class Up>
        self &write(const std::pair<Tp, Up> &p) { return write(p.first).space().write(p.second); }
        template <typename... Ts>
        self &write(const std::tuple<Ts...> &p)
        {
            apply([&](Ts const &...targs)
                                                                                                             {std::size_t n{0};((write(targs).space_if(++n!=sizeof...(Ts))),...); }, p);
            return *this;
        }
        self &linebreak() { return write('\n'); }
        self &linebreak_if(bool flag) { return flag ? linebreak() : *this; }
        self &space() { return write(' '); }
        self &space_if(bool flag) { return flag ? space() : *this; }
        template <class Tp>
        self &operator<<(const Tp &val) { return write(val); }
    };
    const std::size_t BUFFER_SIZE = (1 << 21) + 5;
    FastIn<BUFFER_SIZE> fin;
    FastOut<BUFFER_SIZE, 21> fout;
};
#define cin fast_io::fin
#define cout fast_io::fout
/*
#include<atcoder/all>
using namespace atcoder;
*/
using namespace std;
namespace __LYC__
{
    template<typename T>
    T exgcd(T a, T b, T &x, T &y){
        if (b == 0) return x=1,y=0,a;
        T g = exgcd(b, a % b, x, y);
        T tmpx = x;x = y;y = tmpx - y * (a / b);
        return g;
    }
    template<typename T>
    T finv(T a, T m){
        T x, y;
        if (exgcd(a, m, x, y) != 1) return 0;
        x %= m;
        if (x < 0) x += m;
        return x;
    }
};
#define lowbit(x) ((x)&(1+(~(x))))
using __LYC__::finv, __LYC__::exgcd;
// #define int long long
using ll=long long;
using uint=unsigned int;
using ushort=unsigned short;
using ull=unsigned long long;
using LLL=__int128;
using uLLL=unsigned __int128;
const int N = 2e6, INF = 1e9,P=998244353;
int n,m;
int a[N + 5];
void print(vector<int> &A){
    cout<<A.size()<<"\n";for(int i=0;i<A.size();++i) cout<<A[i]<<" \n"[i==A.size()-1];}
#define debug(x) cout<<#x<<": "<<x<<"\n";
int fa[N+5];
ll dp[N+5][3][3],g[3][3];
vector<int> gph[N+5];
void dfs(int u){
    for(int j=-1;j<=1;++j) dp[u][j+1][j+1]=a[u]*j;
    for(int v:gph[u]){
        if(v==fa[u]) continue;
        fa[v]=u;
        dfs(v);
        for(int j=0;j<3;++j){
            for(int k=j;k<3;++k){
                g[j][k]=-INF;
            }
        }
        for(int j=-1;j<=1;++j){
            for(int k=j;k<=1;++k){
                for(int l=(j==-1?0:-1);l<=1;++l){
                    for(int r=l;r<=(k==1?0:1);++r){
                        g[min({j,j+l})+1][max({k,k+r})+1]=max(g[min({j,j+l})+1][max({k,k+r})+1],dp[u][j+1][k+1]+dp[v][l+1][r+1]);
                    }
                }
            }
        }
        for(int j=0;j<3;++j){
            for(int k=j;k<3;++k) dp[u][j][k]=g[j][k];
        }
    }
}
void solve(int idT){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>a[i];
    for(int i=1;i<=n;++i){
        gph[i].clear();
        for(int j=0;j<3;++j){
            for(int k=0;k<3;++k){
                dp[i][j][k]=-1e18;
            }
        }
    }
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        gph[u].emplace_back(v);
        gph[v].emplace_back(u);
    }
    dfs(1);
    ll ans=-1e18;
    for(int i=0;i<3;++i){
        for(int j=i;j<3;++j){
            ans=max(ans,dp[1][i][j]);
        }
    }
    // cout<<dp[3][0][]<<"\n";
    cout<<ans<<"\n";
}
signed main(){
    // ios::sync_with_stdio(0),cin.tie(0);
    int Tcases = 1;
    cin >> Tcases;
    for(int i=1;i<=Tcases;i++) solve(i);
    return 0;
}
/*

*/