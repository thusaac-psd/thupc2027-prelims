#include <bits/stdc++.h>
typedef long long ll;
using std::min; using std::max;
#define rd() read<ll>()
#define lowbit(x) -x & x
#define E(i, l, r) for (ll i = l; i <= r; ++ i)
template <typename T> inline T read() {
  T x = 0; bool f = 0; char c = getchar();
  while (c < '0' || c > '9') {if (c == '-') f = 1; c = getchar();}
  while (c >= '0' & c <= '9') x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
  return f ? -x : x;
}
template <typename T> void write(T x) {
  if (x < 0) putchar('-'), x = -x;
  if (x / 10) write(x / 10); putchar((x % 10) ^ 48);
}
namespace pigeon {
  const int N = 1e6 + 5;
  int n, m, t[26];
  char a[N], b[N];
  void Main() {
    scanf("%s", a + 1);
    scanf("%s", b + 1);
    E(i, 0, 25) t[i] = 0;
    n = strlen(a + 1), m = strlen(b + 1);
    E(i, 1, n) ++ t[a[i] - 'a'];
    E(i, 1, m) -- t[b[i] - 'a'];
    E(i, 0, 25) if (abs(t[i]) & 1) {printf("0"); return;}
    printf("1");
  }
}
int main() {
  int T = rd();
  while (T --) pigeon::Main();
  return 0;
}