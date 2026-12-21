#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vpii = vector<pii>;
using vvi = vector<vi>;

constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr int inf = 0x3f3f3f3f;

#define rep(i, a, b) for (int i = (a), i##_end = (b); i <= i##_end; ++i)
#define per(i, a, b) for (int i = (a), i##_end = (b); i >= i##_end; --i)

#define endl '\n'
#define fi first
#define se second
#define mp(x, y) make_pair((x), (y))
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb emplace_back

template<class T> inline void tomin(T& x, const T& y) { x = min(x, y); }
template<class T> inline void tomax(T& x, const T& y) { x = max(x, y); }
inline bool ck(ull mask, int i) { return (mask >> i) & 1; }
template<class T> inline int sz(const T& x) { return (int)x.size(); }

inline void yes() { cout << "YES\n"; }
inline void no() { cout << "NO\n"; }

#ifdef LOCAL
#define debug(x) cerr << #x << " = " << (x) << '\n'
#define FLG do { cerr << "Alive!\n"; } while (0)
#else
#define debug(x)
#define FLG
#endif

template<class T, class Container = vector<T>, class Compare = less<T>>
using pq = priority_queue<T, Container, Compare>;
template<class K, class V>
using umap = unordered_map<K, V>;

string A, B;

void work() {
    cin >> A >> B;
    int cntA[26] = {0}, cntB[26] = {0};
    for (char c : A) cntA[c - 'a']++;
    for (char c : B) cntB[c - 'a']++;
    rep (i, 0, 25) if (cntA[i] % 2 != cntB[i] % 2) return cout << 0, void();
    cout << 1;
}

int T;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> T;
    while (T--) work();
    cout << endl;

    return 0;
}