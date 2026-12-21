#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using i128 = __int128;
using ui = unsigned int;
using ull = unsigned long long;
using u128 = unsigned __int128;
using ld = long double;
using pii = pair<int, int>;
const int MAXN = 2e3 + 5;
const int mod = 1e9 + 7;

template<typename T> T lowbit(T x) { return x & -x; }
template<typename T> void chkMin(T &x, T y) { x = y < x ? y : x; }
template<typename T> void chkMax(T &x, T y) { x = x < y ? y : x; }
constexpr int lg2(ui x) { return 31 ^ __builtin_clz(x); }
constexpr int lg2(ull x) { return 63 ^ __builtin_clzll(x); }

namespace ModHelper {
	template<typename T, T P>
	constexpr enable_if_t<is_unsigned<T>::value, T> addMod(T x, T y) {
		x += y;
		return make_signed_t<T>(x - P) >= 0 ? x - P : x;
	}
	template<typename T, T P>
	constexpr enable_if_t<is_unsigned<T>::value, T> subMod(T x, T y) {
		x -= y;
		return make_signed_t<T>(x) < 0 ? x + P : x;
	}
	template<ui P>
	constexpr ui mulMod(ui x, ui y) { return (ull)x * y % P; }
	template<ull P>
	constexpr ull mulMod(ull x, ull y) { return (u128)x * y % P; }
	constexpr ll invMod(ll a, ll p) {
		a %= p;
		if (!a) return 0;
		ll s = p, t = a, c1 = 0, c2 = 1;
		while (t) {
			ull q = s / t;
			s -= t * q;
			c1 -= c2 * q;
			swap(s, t);
			swap(c1, c2);
		}
		return c1 < 0 ? c1 + p / s : c1;
	}
}

template<typename T, T P, enable_if_t<is_unsigned<T>::value, int> = 0>
class ModIntBase {
	T x;
public:
	constexpr ModIntBase() : x(0) {}
	template<typename U, enable_if_t<is_unsigned<U>::value, int> = 0>
	constexpr ModIntBase(U x_) : x(x_ % P) {}
	template<typename U, enable_if_t<is_signed<U>::value, int> = 0>
	constexpr ModIntBase(U x_) : x([&]() -> T {
		using V = make_unsigned_t<U>;
		if (x_ >= 0) return x_ % P;
		else {
			T res = -V(x_) % P;
			return !res ? 0 : P - res;
		}
	}()) {}
	static constexpr ModIntBase get(T x) {
		ModIntBase res;
		res.x = x;
		return res;
	}
	constexpr static T mod() { return P; }
	constexpr T val() const { return x; }
	inline constexpr ModIntBase operator-() const {
		ModIntBase res;
		res.x = !x ? 0 : P - x;
		return res;
	}
	inline constexpr ModIntBase inv() const { return get(ModHelper::invMod(x, P)); }
	inline constexpr ModIntBase &operator+=(ModIntBase rhs) {
		x = ModHelper::addMod<T, P>(x, rhs.x);
		return *this;
	}
	inline constexpr ModIntBase &operator-=(ModIntBase rhs) {
		x = ModHelper::subMod<T, P>(x, rhs.x);
		return *this;
	}
	inline constexpr ModIntBase &operator*=(ModIntBase rhs) {
		x = ModHelper::mulMod<P>(x, rhs.x);
		return *this;
	}
	inline constexpr ModIntBase &operator/=(ModIntBase rhs) {
		return *this *= rhs.inv();
	}
	friend inline constexpr ModIntBase operator+(ModIntBase lhs, ModIntBase rhs) { return lhs += rhs; }
	friend inline constexpr ModIntBase operator-(ModIntBase lhs, ModIntBase rhs) { return lhs -= rhs; }
	friend inline constexpr ModIntBase operator*(ModIntBase lhs, ModIntBase rhs) { return lhs *= rhs; }
	friend inline constexpr ModIntBase operator/(ModIntBase lhs, ModIntBase rhs) { return lhs /= rhs; }
	inline constexpr ModIntBase &operator++() {
		if (++x == P) x = 0;
		return *this;
	}
	inline constexpr ModIntBase operator++(int) {
		ModIntBase res = *this;
		if (++x == P) x = 0;
		return res;
	}
	inline constexpr ModIntBase &operator--() {
		if (!x--) x = P - 1;
		return *this;
	}
	inline constexpr ModIntBase operator--(int) {
		ModIntBase res = *this;
		if (!x--) x = P - 1; 
		return res;
	}
	friend istream &operator>>(istream &is, ModIntBase &v) {
		ll y;
		is >> y;
		v = y;
		return is;
	}
	friend ostream &operator<<(ostream &os, const ModIntBase &v) {
		return os << v.val();
	}
};

using mint = ModIntBase<ui, mod>;

int tc, n, k, a[MAXN], c[MAXN];
int top, stk[MAXN];
bool mark[MAXN];
mint dp[MAXN];
vector<int> T[MAXN];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> tc;
	while (tc--) {
		cin >> n >> k;
		for (int i = 1; i <= n; ++i) T[i].clear();
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			T[u].emplace_back(v);
			T[v].emplace_back(u);
		}
		for (int i = 1; i <= n; ++i) cin >> a[i];

		int h = -k / 2;
		mint ans = 0;
		for (int r = 1; r <= n; ++r) {
			int cnt = 0;
			fill(c + 1, c + n + 1, 0);
			fill(mark + 1, mark + n + 1, false);

			auto dfs1 = [&](auto &&self, int u, int fu) -> void {
				stk[++top] = u;
				if ((a[u] > a[r] || (a[u] == a[r] && u > r)) && a[u] - a[r] == top + k) {
					++cnt;
					if (k <= 0 && (~k & 1)) {
						if (!h) mark[u] = true;
						else ++c[stk[top - h + 1]];
					}
				}
				for (int v : T[u]) {
					if (v != fu) self(self, v, u);
				}
				--top;
			};

			top = -1;
			dfs1(dfs1, r, 0);

			if (k > 0 || (k & 1)) {
				ans += cnt + 1;
				continue;
			}

			auto dfs2 = [&](auto &&self, int u, int fu) -> void {
				mint f = 1, g = 0;
				for (int v : T[u]) {
					if (v == fu) continue;
					self(self, v, u);
					g = g * (c[v] + 1) + f * dp[v];
					f *= c[v] + 1;
				}
				dp[u] = (f + g) * (mark[u] + 1) - 1;
			};

			dfs2(dfs2, r, 0);
			ans += dp[r] + 1;
		}

		cout << ans << '\n';
	}
	
	return 0;
}