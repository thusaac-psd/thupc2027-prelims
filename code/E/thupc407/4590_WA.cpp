#include <bits/stdc++.h>
char buf[1000010], obuf[1000010], *p1, *p2, *p3=obuf;
#define gc (p1==p2&&(p2=(p1=buf)+fread(buf, 1, 1000000, stdin), p1==p2) ? EOF : *p1++)
#define pc(x) (p3==obuf+1000000&&fwrite(p3=obuf, 1, 1000000, stdout), *p3++=(x))
#define LF pc('\n')
#define SP pc(' ')
#define ll unsigned long long
#define ui unsigned int
#define N 1000005
#define M 1000005
#define K 20
#define INF 0x3f3f3f3f
#define mod 1000000007
#define tT template<typename T>
#define tA template<typename T, typename... Ts>
#define TX for(ui i=head[u]; i; i=edge[i].nxt)
using namespace std;
const ui _2[31]= { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824 } ;
tT inline T Ad(const T x) { return x<mod ? x : x%mod; }
tT inline T ad(const T x) { return x<mod ? x : x-mod; }
tT inline void S(T& a, T& b) { a^=b, b^=a, a^=b; }
namespace M_K_W_ {
	tT inline T max(const T a, const T b) { return a>b ? a : b; }
	tT inline T min(const T a, const T b) { return a<b ? a : b; }
	ui n;
	string s;
	inline void solve() {
		cin >> n; --n;
		cout << (n+2>>1) << '\n';
		for(ui i=1; i<=n+2>>1; ++i) cout << i << ' ' << n+i-(n+2>>1) << '\n';
		cout.flush();
		cin >> s;
		ui pre=n;
		for(ui i=0; i<n+2>>1; ++i)
			if(s[i]&1) pre=min(pre, i+1);
			else if(pre<n) return cout << i << endl, void();
		if(pre<n) cout << n+pre-(n+2>>1) << endl;
		else cout << n+1 << endl;
	}
	inline void main() {
		solve();
	}
}
int main() {
	M_K_W_ :: main();
	fwrite(obuf, 1, p3-obuf, stdout);
	return 0;
}