// 如果所有跨度的最大公约数大于1，世界被分裂，绝对无解
// https://judge.yosupo.jp/submission/203028
#include "bits/stdc++.h"
using namespace std;
using ui = unsigned; using db = long double; using ll = long long; using ull = unsigned long long;
template<class T1, class T2> istream &operator>>(istream &cin, pair<T1, T2> &a) { return cin >> a.first >> a.second; }
template <std::size_t Index = 0, typename... Ts> typename std::enable_if<Index == sizeof...(Ts), void>::type tuple_read(std::istream &is, std::tuple<Ts...> &t) { }
template <std::size_t Index = 0, typename... Ts> typename std::enable_if < Index < sizeof...(Ts), void>::type tuple_read(std::istream &is, std::tuple<Ts...> &t) { is >> std::get<Index>(t); tuple_read<Index + 1>(is, t); }
template <typename... Ts>std::istream &operator>>(std::istream &is, std::tuple<Ts...> &t) { tuple_read(is, t); return is; }
template<class T1> istream &operator>>(istream &cin, valarray<T1> &a);
template<class T1> istream &operator>>(istream &cin, vector<T1> &a) { for (auto &x : a) cin >> x; return cin; }
template<class T1> istream &operator>>(istream &cin, valarray<T1> &a) { for (auto &x : a) cin >> x; return cin; }
template<class T1, class T2> bool cmin(T1 &x, const T2 &y) { if (y < x) { x = y; return 1; } return 0; }
template<class T1, class T2> bool cmax(T1 &x, const T2 &y) { if (x < y) { x = y; return 1; } return 0; }
template<class T1> vector<T1> range(T1 l, T1 r, T1 step = 1) { assert(step > 0); int n = (r - l + step - 1) / step, i; vector<T1> res(n); for (i = 0; i < n; i++) res[i] = l + step * i; return res; }
template<class T1> basic_string<T1> operator*(const basic_string<T1> &s, int m) { auto r = s; m *= s.size(); r.resize(m); for (int i = s.size(); i < m; i++) r[i] = r[i - s.size()]; return r; }
using lll = __int128;
using ulll = __uint128_t;
istream &operator>>(istream &cin, lll &x) { bool flg = 0; x = 0; static string s; cin >> s; if (s[0] == '-') flg = 1, s = s.substr(1); for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, lll x) { static char s[60]; if (x < 0) cout << '-', x = -x; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }
istream &operator>>(istream &cin, ulll &x) { bool flg = 0; x = 0; static string s; cin >> s; for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, ulll x) { static char s[60]; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }
#if !defined(ONLINE_JUDGE)&&defined(LOCAL)
#include "my_header/debug.h"
#else
#define dbg(...) 0
#endif
template<class T1, class T2> ostream &operator<<(ostream &cout, const pair<T1, T2> &a) { return cout << a.first << ' ' << a.second; }
template<class T1, class T2> ostream &operator<<(ostream &cout, const vector<pair<T1, T2>> &a) { for (auto &x : a) cout << x << '\n'; return cout; }
template<class T1> ostream &operator<<(ostream &cout, vector<T1> a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << ' ' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const valarray<T1> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << ' ' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<valarray<T1>> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << '\n' << a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<vector<T1>> &a) { int n = a.size(); if (!n) return cout; cout << a[0]; for (int i = 1; i < n; i++) cout << '\n' << a[i]; return cout; }
#define all(x) (x).begin(),(x).end()
#define print(...) cout<<format(__VA_ARGS__)
#define println(...) cout<<format(__VA_ARGS__)<<'\n'
#define err(...) cerr<<format(__VA_ARGS__)
#define errln(...) cerr<<format(__VA_ARGS__)<<'\n'
#define func(name, ret, ...) function<ret(__VA_ARGS__)> name = [&]( __VA_ARGS__ )
using i64 = lll;
using u64 = uint64_t;
using f64 = double_t;
const i64 inf = 1e18;
#define ssize(x) ((int)(x).size())
struct RollbackUnionFind {
    vector<pair<int, int>> stack;
    vector<int> uf;
    RollbackUnionFind(int n) : uf(n, -1) { }
    int find(int u) { return uf[u] < 0 ? u : find(uf[u]); }
    int time() { return ssize(stack); }
    bool merge(int u, int v) {
        if ((u = find(u)) == (v = find(v))) return false;
        if (uf[u] < uf[v]) swap(u, v);
        stack.emplace_back(u, uf[u]);
        uf[v] += uf[u];
        uf[u] = v;
        return true;
    }
    void rollback(int t) {
        while (ssize(stack) > t) {
            auto [u, uf_u] = stack.back();
            stack.pop_back();
            uf[uf[u]] -= uf_u;
            uf[u] = uf_u;
        }
    }
};
struct Skew {
    int u, v;
    i64 w, lazy;
    Skew *chl, *chr;
    static Skew *merge(Skew *x, Skew *y) {
        if (not x) return y;
        if (not y) return x;
        if (x->w > y->w) swap(x, y);
        x->push();
        x->chr = merge(x->chr, y);
        swap(x->chl, x->chr);
        return x;
    }
    Skew(tuple<int, int, i64> e) : lazy(0) {
        tie(u, v, w) = e;
        chl = chr = nullptr;
    }
    void add(i64 x) {
        w += x;
        lazy += x;
    }
    void push() {
        if (chl) chl->add(lazy);
        if (chr) chr->add(lazy);
        lazy = 0;
    }
    Skew *pop() {
        push();
        return merge(chl, chr);
    }
};

pair<i64, vector<int>> directed_minimum_spanning_tree(int n, const vector<tuple<int, int, i64>> &edges, int s) {
    i64 ans = 0;
    vector<Skew *> heap(n), in(n);
    RollbackUnionFind uf(n), rbuf(n);
    vector<pair<Skew *, int>> cycles;
    for (auto [u, v, w] : edges) heap[v] = Skew::merge(heap[v], new Skew({u, v, w}));
    for (int i = 0; i < n; i += 1) {
        if (i == s) continue;
        for (int u = i;;) {
            if (not heap[u]) return { };
            ans += (in[u] = heap[u])->w;
            in[u]->add(-in[u]->w);
            int v = rbuf.find(in[u]->u);
            if (uf.merge(u, v)) break;
            int t = rbuf.time();
            while (rbuf.merge(u, v)) {
                heap[rbuf.find(u)] = Skew::merge(heap[u], heap[v]);
                u = rbuf.find(u);
                v = rbuf.find(in[v]->u);
            }
            cycles.emplace_back(in[u], t);
            while (heap[u] and rbuf.find(heap[u]->u) == rbuf.find(u)) heap[u] = heap[u]->pop();
        }
    }
    reverse(all(cycles));
    for (auto [p, t] : cycles) {
        int u = rbuf.find(p->v);
        rbuf.rollback(t);
        int v = rbuf.find(in[u]->v);
        in[v] = exchange(in[u], p);
    }
    vector<int> res(n, -1);
    for (int i = 0; i < n; i += 1) res[i] = i == s ? i : in[i]->u;
    return {ans, res};
}
int main()
{
    ios::sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(15);
    int n, m, s, i;
    cin >> n >> m;
    vector<vector<int>> G1(n), G2(n);
    vector<array<int, 3>> eg(m);
    lll base = 0;
    for (auto &[u, v, w] : eg)
    {
        cin >> u >> v >> w;
        --u, --v;
        G1[u].push_back(v);
        G2[v].push_back(u);
    }
    cin >> s; --s;
    queue<int> q;
    q.push(s);
    int sz;
    cin >> sz;
    vector<int> a(sz);
    for (int &u : a) cin >> u, --u;
    vector<int> rs(n), rq(n);
    rs[s] = 1;
    while (q.size())
    {
        int u = q.front();
        q.pop();
        for (int v : G1[u]) if (!rs[v]) rs[v] = 1, q.push(v);
    }
    {
        auto b = a;
        a = { };
        for (int x : b) if (rs[x]) a.push_back(x);
        sz = a.size();
        assert(sz);
    }
    for (int u : a) if (!rq[u]) rq[u] = 1, q.push(u);
    while (q.size())
    {
        int u = q.front();
        q.pop();
        for (int v : G2[u]) if (!rq[v]) rq[v] = 1, q.push(v);
    }
    vector<tuple<int, int, i64>> egg;
    vector<int> ys(n, -1);
    int id = 0;
    assert(rq[s]);
    for (i = 0; i < n; i++) if (rs[i] && rq[i]) ys[i] = id++;
    for (int x : a) assert(ys[x] != -1);
    for (auto [u, v, w] : eg) if (ys[u] != -1 && ys[v] != -1)
        base += w, egg.push_back({ys[u], ys[v], inf - w});
    for (i = 0; i < n; i++)
        if (i != s && ys[i] != -1)
            egg.push_back({ys[s], ys[i], inf});
    for (i = 0; i < sz; i++)
        egg.push_back({ys[a[i]], ys[a[(i + 1) % sz]], (i64)0});
    auto [res, way] = directed_minimum_spanning_tree(id, egg, ys[s]);
    res = inf * (id - sz) - res;
    cout << base - res << endl;
}
