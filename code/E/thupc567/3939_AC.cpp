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
const int kN = 105000;
mt19937_64 engine(0);
ull hsh[kN], pre[kN];
char s[kN];
int n, m;
int main() { 
	n = in(), m = (n + 1) / 2;
	_rep(i,1,m) hsh[i] = engine();
	outln(m); 
	int l = 1, r = m;
	_rep(i,1,m) {
		out(l), outln(r);
		pre[l] ^= hsh[i], pre[r + 1] ^= hsh[i];
		++l, ++r;
	}
	_rep(i,1,n) pre[i] ^= pre[i - 1];
	fflush(stdout);
	scanf("%s", s + 1);
	ull H = 0;
	_rep(i,1,m) if(s[i] == '1') H ^= hsh[i];
	_rep(i,1,n) if(H == pre[i]) {
		outln(i);
		fflush(stdout);
	}
	return 0;
}
