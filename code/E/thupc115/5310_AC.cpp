// E
// I often recall the past.
#include <cstdio>
using namespace std;

#define DEBUG

#ifndef DEBUG
char buf[1 << 21], *p1 = buf, *p2 = buf, buf_[1 << 21], *pp = buf_;
#define gc() ((p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2)) ? EOF : *p1++)
#define pc(c) (((pp - buf_ == (1 << 21)) ? (fwrite(buf_, 1, 1 << 21, stdout), pp = buf_) : pp), *pp++ = (c))
#define fl() (fwrite(buf_, 1, pp - buf_, stdout), pp = buf_, 0)
#else
#define gc() getchar()
#define pc(c) putchar(c)
#define fl() 0
#endif // DEBUG
template <typename T>
T read() {T x = 0; int f = 1, c = gc(); while (c < '0' || c > '9') {if (c == '-') f = -1; else if (c == EOF) return 0; c = gc();} while (c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + (c ^ 48); c = gc();} return x * f;}
template <typename T>
void write(T x) {if (x < 0) {pc('-'); x = -x;} if (x > 9) write(x / 10); pc('0' + x % 10);}
template <typename T>
void writeln(T x) {write(x); pc('\n');}
template <typename T>
void write(T x, char c) {write(x); pc(c);}
template <typename T>
T min_(T x, T y) {return x < y ? x : y;}
template <typename T>
T max_(T x, T y) {return x < y ? y : x;}

namespace SegTreap {
#define N 100005
int n, m, le[N], ri[N];
/*void build_(int l, int r) {
	if (l == r) return;
	int mid = (l + r) >> 1;
	if (mid > l && mid + 1 < r) {
		int mid_ = (l + mid) >> 1;
		int mid__ = (r + mid + 1) >> 1;
		le[++m] = mid_ + 1; ri[m] = mid__;
	} else if (mid > l) {
		int mid_ = (l + mid) >> 1;
		le[++m] = l; ri[m] = mid_;
	} build_(l, mid); build_(mid + 1, r);
}*/
char s[N];
/*int p = 0;
int getans(int l, int r) {
	if (l == r) return l;
	int mid = (l + r) >> 1;
	while (++p) {
		if (l <= ri[p] && r >= le[p]) break;
	} if (ri[p] == mid) {
		if (s[p] == '1') return getans(l, mid);
		return getans(mid + 1, r);
	} else {
		if (s[p] == '1') return getans(mid + 1, r);
		return getans(l, mid);
	}
}*/
int main() {
	/*n = read<int>();
	le[++m] = 1; ri[m] = ((n + 1) >> 1);
	build_(1, n);
	writeln(m);
	for (int i = 1; i <= m; i++) write(le[i], ' '), writeln(ri[i]);
	fl(); fflush(stdout);
	for (int i = 1; i <= m; i++) {
		char op = gc(); while (op != '0' && op != '1') op = gc();
		s[i] = op;
	} writeln(getans(1, n));
	fl(); fflush(stdout);
	return 0;*/
	/*int P;
	for (n = 2; n <= 10000; n++) {
		if (n % 100 == 0) printf("%d\n", n);
		m = 0;
		le[++m] = 1; ri[m] = ((n + 1) >> 1);
		build_(1, n);
		if (m != (n + 1) / 2) {
			writeln(n);
			return fl();
		}
		for (P = 1; P <= n; P++) {
			if (n % 100 == 0 && P % 100 == 0) printf("    %d\n", P);
			for (int i = 1; i <= m; i++) {
				s[i] = ((le[i] <= P && P <= ri[i]) ? '1' : '0');
			} p = 0; if (getans(1, n) != P) {
				write(n, ' '), writeln(P);
				return fl();
			}
		}
	} writeln(-1);*/
	n = read<int>();
	writeln((n + 1) / 2);
	for (int i = 1; i <= (n + 1) / 2; i++) {
		write(i, ' '), writeln(i + (n - 1) / 2);
	} fl(); fflush(stdout);
	for (int i = 1; i <= (n + 1) / 2; i++) {
		char op = gc(); while (op != '0' && op != '1') op = gc();
		s[i] = op;
	} if (s[1] == '1') {
		int i = 1;
		for (; i <= (n + 1) / 2; i++) if (s[i] == '0') break;
		writeln(--i);
	} else {
		int i = 1;
		for (; i <= (n + 1) / 2; i++) if (s[i] == '1') break;
		writeln(i + (n - 1) / 2);
	} fl(); fflush(stdout);
	return fl();
}
} int main() {return SegTreap::main();}
// Where should I stay? I ask myself.