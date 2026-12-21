#include <bits/stdc++.h>

constexpr int M_X = 1 << 20;

char buf[M_X], *p1, *p2;

inline char gc() {
  if (p1 == p2) {
    p1 = buf;
    p2 = p1 + fread(buf, 1, M_X, stdin);
  }
  return p1 == p2 ? EOF : *p1++;
}

char pbuf[M_X], *pp = pbuf;

inline void orbit() {
  fwrite(pbuf, 1, pp - pbuf, stdout);
  pp = pbuf;
}

inline void pc(char ch) {
  if (pp - pbuf == M_X) orbit();
  *pp++ = ch;
}

int read() {
  int x = 0;
  char ch = gc();
  while (!::isdigit(ch)) ch = gc();
  while (::isdigit(ch)) {
    x = x * 10 + ch - '0';
    ch = gc();
  }
  return x;
}

void write(int x) {
  static int stk[28];
  if (x < 0) {
    pc('-');
    x = -x;
  }
  int top = 0;
  do {
    stk[top++] = x % 10;
    x /= 10;
  } while (x);
  while (top) pc(char(stk[--top] + '0'));
  pc('\n');
}

struct Pr {
  Pr(int dd, int kk) : d{dd}, k{kk} {}

  int d, k;
};

constexpr int N = 4e6 + 1, Ns = N + 4, LogN = 23;

int T, n, q[Ns], pre[Ns], cnt[LogN][Ns], rev[LogN][Ns];
std::vector<Pr> st[Ns * 2];

int main() {
  for (int k = 1; (1 << k) <= N; ++k) {
    for (int i = 0; i < (1 << (k - 1)); ++i) {
      rev[k][i] = rev[k - 1][i] << 1;
      rev[k][i | (1 << (k - 1))] = rev[k][i] | 1;
    }
  }
  for (int i = 1; i <= N; ++i)
    for (int k = 1; (1 << k) <= N; ++k)
      if (rev[k][i]) st[N + i - rev[k][i]].emplace_back(i, k);
  for (T = read(); T--;) {
    n = read();
    for (int k = 0; (1 << k) <= n; ++k) std::fill(cnt[k], cnt[k] + n + 1, 0);
    for (int i = 1, p; i <= n; ++i) {
      p = read();
      q[p] = i;
      pre[i] = pre[i - 1] + (i == p);
      if (i == p)
        for (int k = 0; (1 << k) <= n; ++k) ++cnt[k][i];
    }
    for (int i = 1; i <= n; ++i)
      for (auto&& [d, k] : st[N + i - q[i]])
        if (d < i)
          ++cnt[k][i - d];
        else
          break;
    int Ans = pre[n];
    for (int k = 0; (1 << k) <= n; ++k)
      for (int i = 1; i + (1 << k) - 1 <= n; ++i)
        Ans = std::max(
            Ans, pre[n] - (pre[i + (1 << k) - 1] - pre[i - 1]) + cnt[k][i]);
    write(Ans);
  }
  orbit();
}