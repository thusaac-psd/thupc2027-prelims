// F
// I often recall the past.
#include <cstdio>
#include <vector>
using namespace std;

//#define DEBUG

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
#define N 200005
#define ll long long
int _, n; ll a[N];
ll gcd(ll x, ll y) {return y == 0 ? x : gcd(y, x % y);}
int num[100][100], num_[100], cnt[100];
int cnt_r[100][100], cnt_d[100][100];
vector<int> vc[100][100];
int main() {
	_ = read<int>(); while (_--) {
		n = read<int>();
		for (int i = 1; i <= n; i++) a[i] = read<ll>();
		ll d = 0;
		for (int i = 1; i <= n; i++) d = gcd(d, a[i]);
		for (int i = 1; i <= n; i++) a[i] /= d;
		ll sum = 0;
		for (int i = 1; i <= n; i++) sum += a[i];
		ll xx = sum;
		int p = 0, q = 0;
		while (xx % 2 == 0) xx /= 2, p++;
		while (xx % 3 == 0) xx /= 3, q++;
		if (xx > 1) {pc('N'), pc('o'), pc('\n'); continue;}
		bool flg = false;
		for (int i = 1; i <= n; i++) if (sum % a[i]) {
			flg = true; break;
		} if (flg) {pc('N'), pc('o'), pc('\n'); continue;}
		for (int i = 0; i <= p; i++) for (int j = 0; j <= q; j++) {
			num[i][j] = cnt_r[i][j] = cnt_d[i][j] = 0;
			vector<int>().swap(vc[i][j]);
		} for (int j = 0; j <= q; j++) num_[j] = 0;
		num_[q] = 1;
		for (int i = 1; i <= n; i++) {
			int x = 0, y = 0;
			xx = a[i];
			while (xx % 2 == 0) xx /= 2, x++;
			while (xx % 3 == 0) xx /= 3, y++;
			num[x][y]++; vc[x][y].push_back(i);
		} flg = false;
		for (int i = p; i >= 0 && !flg; i--) {
			//printf("i: %d\n", i);
			for (int j = 0; j <= q; j++) {
				cnt[j] = num[i][j];
				if (j) cnt[j] += cnt[j - 1];
				cnt[j] = max_(cnt[j] - num_[j], 0);
				(cnt[j] += 2) /= 3;
				//printf("%d%c", cnt[j], " \n"[j == q]);
			} if (cnt[q]) {
				flg = true; break;
			} for (int j = q; j; j--) {
				cnt_r[i][j - 1] = cnt[j - 1];
				num_[j] -= cnt[j - 1];
				num_[j - 1] += cnt[j - 1] * 3;
			} for (int j = 0; j <= q; j++) num_[j] -= num[i][j];
			if (i == 0) {
				for (int j = 0; j <= q; j++) if (num_[j]) flg = true;
				break;
			} for (int j = 0; j <= q; j++) {
				cnt_d[i - 1][j] = num_[j];
				num_[j] <<= 1;
				//printf("%d%c", num_[j], " \n"[j == q]);
			}
		} if (flg) {pc('N'), pc('o'), pc('\n'); continue;}
		pc('Y'), pc('e'), pc('s'), pc('\n');
		/*printf("cnt_r:\n");
		for (int i = 0; i <= p; i++) for (int j = 0; j <= q; j++) printf("%d%c", cnt_r[i][j], " \n"[j == q]);
		printf("cnt_d:\n");
		for (int i = 0; i <= p; i++) for (int j = 0; j <= q; j++) printf("%d%c", cnt_d[i][j], " \n"[j == q]);*/
		int NUM = 0;
		for (int i = 0; i <= p; i++) for (int j = 0; j <= q; j++) NUM += cnt_r[i][j] + cnt_d[i][j];
		writeln(NUM);
		for (int i = 0; i <= p; i++) {
			for (int j = 0; j <= q; j++) {
				for (int k = 1; k <= cnt_r[i][j]; k++) {
					pc('3'); pc(' ');
					int mn = 0x3f3f3f3f;
					write(vc[i][j].back(), ' '); mn = min_(vc[i][j].back(), mn); vc[i][j].pop_back();
					write(vc[i][j].back(), ' '); mn = min_(vc[i][j].back(), mn); vc[i][j].pop_back();
					writeln(vc[i][j].back());    mn = min_(vc[i][j].back(), mn); vc[i][j].pop_back();
					vc[i][j + 1].push_back(mn);
				} for (int k = 1; k <= cnt_d[i][j]; k++) {
					pc('2'); pc(' ');
					int mn = 0x3f3f3f3f;
					write(vc[i][j].back(), ' '); mn = min_(vc[i][j].back(), mn); vc[i][j].pop_back();
					writeln(vc[i][j].back());    mn = min_(vc[i][j].back(), mn); vc[i][j].pop_back();
					vc[i + 1][j].push_back(mn);
				}
			}
		}
	} return fl();
}
} int main() {return SegTreap::main();}
// Where should I stay? I ask myself.