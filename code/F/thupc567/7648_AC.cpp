#include <bits/stdc++.h>
using namespace std;
#define _rep(i_,a_,b_) for(int i_ = (a_); i_ <= (b_); ++i_)
#define mid ((L+R) >> 1)
#define multiCase() int testCnt = in(); _rep(curCase,1,testCnt)
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
using ll = long long;
using pii = pair<int,int>;
using ull = unsigned long long;
const int inf = 0x3f3f3f3f;
const ll inf64 = 0x3f3f3f3f3f3f3f3fll;
int in(void) { int x; scanf("%d", &x); return x; } ll inl(void) { ll x; scanf("%lld", &x); return x; }
void out(int x) { printf("%d ", x); } void outln(int x) { printf("%d\n", x); }
void out(unsigned x) { printf("%u ", x); } void outln(unsigned x) { printf("%u\n", x); }
void out(ll x) { printf("%lld ", x); } void outln(ll x) { printf("%lld\n", x); }
void out(ull x) { printf("%llu ", x); } void outln(ull x) { printf("%llu\n", x); }
template<typename T, typename U> void chkmax(T &a, const U &b) { if(b > a) a = b; } 
template<typename T, typename U> void chkmin(T &a, const U &b) { if(b < a) a = b; } 
const int kN = 205000;
ll pw3[41];
int n; ll a[kN];
pii get_pos(ll& v) {
	int x = 0, y = 0;
	while(v % 2 == 0) v /= 2, ++x;
	while(v % 3 == 0) v /= 3, ++y;
	return pii(x, y);
}
vector<int> idx[70][40];
int mp[70][40];
int main() {
	pw3[0] = 1; _rep(i,1,40) pw3[i] = pw3[i - 1] * 3; 
	multiCase() {
		n = in();
		memset(mp, 0, sizeof(mp));
		_rep(i,0,69) _rep(j,0,39) idx[i][j].clear();
		ll sum = 0;
		_rep(i,1,n) {
			a[i] = inl(), sum += a[i];
			auto [x, y] = get_pos(a[i]);
			// debug("%d %d\n", x, y);
			++mp[x][y], idx[x][y].push_back(i);
		}
		bool flg = 1; _rep(i,1,n) if(a[i] != a[1]) flg = 0;
		auto [x, y] = get_pos(sum); if(sum != a[1]) flg = 0;
		// debug("goal: %d %d\n", x, y);
		vector<tuple<int,int,int,int>> ans;
		_rep(i,0,x - 1) {
			ll borrowed = 0;
			for(int j = y; ~j; --j) {
				borrowed *= 3;
				// debug("i = %d, j = %d, mp = %d\n", i, j, mp[i][j]);
				if(mp[i][j] < borrowed) ans.emplace_back(i, j, borrowed, 0), borrowed -= mp[i][j];
				else {
					ans.emplace_back(i, j, borrowed, 0);
					mp[i][j] -= borrowed, borrowed = 0;
					if(mp[i][j] & 1) borrowed = 1, ++mp[i][j];
					ans.emplace_back(i, j, mp[i][j], 1);
					mp[i + 1][j] += mp[i][j] / 2;
				}
			}
			if(borrowed) flg = 0;
		}
		_rep(j,0,y - 1) { if(mp[x][j] % 3) flg = 0; ans.emplace_back(x, j, mp[x][j], 0), mp[x][j + 1] += mp[x][j] / 3; }
		if(mp[x][y] != 1) flg = 0;
		if(!flg) {
			puts("No"); 
			continue;
		} 
		puts("Yes");
		sort(ans.begin(), ans.end(), [](auto x, auto y) { return get<0>(x) != get<0>(y) ? get<0>(x) < get<0>(y) : get<1>(x) < get<1>(y); });
		sum = 0;
		for(auto &[a, b, x, d] : ans) if(!d) sum += x / 3; else sum	+= x / 2;
		outln(sum);
		for(auto &[a, b, x, d] : ans) {
			if(d == 0) {
				_rep(i,1,x / 3) {
					int v1 = idx[a][b].back(); idx[a][b].pop_back();
					int v2 = idx[a][b].back(); idx[a][b].pop_back();
					int v3 = idx[a][b].back(); idx[a][b].pop_back();
					if(v1 > v2) swap(v1, v2);
					if(v1 > v3) swap(v1, v3);
					if(v2 > v3) swap(v2, v3);
					idx[a][b + 1].push_back(v1);
					printf("3 %d %d %d\n", v1, v2, v3);
				}
			} else {
				_rep(i,1,x / 2) {
					int v1 = idx[a][b].back(); idx[a][b].pop_back();
					int v2 = idx[a][b].back(); idx[a][b].pop_back();
					if(v1 > v2) swap(v1, v2);
					idx[a + 1][b].push_back(v1);
					printf("2 %d %d\n", v1, v2);
				}
			}
		}
		// mp.resize(x + 1); for(auto &u : mp) u.resize(y + 1);
		// vector<vector<ll>> cur(x + 1, vector<ll>(y + 1, 0)), S = cur; 
		// cur[x][y] = 1;
		// _rep(i,0,x) _rep(j,0,y) {
		// 	if(i) S[i][j] += S[i - 1][j];
		// 	if(j) S[i][j] += S[i][j - 1];
		// 	S[i][j] += mp[i][j] * (1ll << i) * pw3[j];
		// }
		// if(S[x][y] != sum) flg = 0;
		// for(int i = x; ~i; --i) for(int j = y; ~j; --j) {
		// 	if(cur[i][j] < mp[i][j]) flg = 0;
		// 	cur[i][j] -= mp[i][j];
		// 	if(i) {
		// 		ll v = S[i - 1][j] / ((1ll << i - 1) * pw3[j])
		// 	}
		// }
	}
	return 0;
}
