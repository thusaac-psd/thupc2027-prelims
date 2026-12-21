#include <bits/stdc++.h>

using i64 = long long;
auto& IG = std::ignore;

#define BUF_SIZ (1 << 20)
char ibuf[BUF_SIZ], *sip = ibuf, *eip = ibuf, obuf[BUF_SIZ], *eop = obuf, *meop = obuf + BUF_SIZ;
#define get_char() (sip == eip && (eip = (sip = ibuf) + fread(ibuf, 1, BUF_SIZ, stdin), sip == eip) ? EOF : *sip++)
#define put_char(ch) (eop == meop && (fwrite(obuf, 1, BUF_SIZ, stdout), eop = obuf), *eop++ = ch)

void read(i64 &x) {
    x = 0;
    i64 f = 1;
    char ch = get_char();
    while (!isdigit(ch)) {
        if (ch == '-') f = -1;
        ch = get_char();
    }
    while (isdigit(ch)) {
        x = x * 10 + ch - '0';
        ch = get_char();
    }
    x *= f;
}

void read(std::string& s) {
    s.clear();
    char ch = get_char();
    while (isspace(ch)) ch = get_char();
    while (!isspace(ch)) {
        s.push_back(ch);
        ch = get_char();
    }
}

void print_dfs(i64 x) {
    if (x > 9) print_dfs(x / 10);
    put_char((char) (x % 10 + '0'));
}

void print(i64 x, char end_ch = '\n') {
    if (x < 0) {
        put_char('-');
        x = -x;
    }
    print_dfs(x);
    put_char(end_ch);
}
i64 n;
std::string s;

void solve(void) {
    read(n), read(s);
    s = ' ' + s;
    i64 cnt1 = 0;
    for (i64 i = 1; i <= n; ++i) {
        cnt1 += (s[i] == '1');
    }
    if (cnt1 & 1) {
        put_char('-');
        put_char('1');
        put_char('\n');
        return;
    }
    std::vector<i64> pos;
    for (i64 i = 1; i <= n; ++i) {
        if (s[i] == '1') pos.emplace_back(i);
    }
    print(pos.size() >> 1);
    for (i64 i = 0; i < (i64) pos.size(); i += 2) {
        print(pos[i + 1], ' ');
    }
    put_char('\n');
}

int main() {
    // IG = freopen("J.in", "r", stdin);
    // IG = freopen("J.out", "w", stdout);

    // std::ios::sync_with_stdio(0);
    // std::cin.tie(0);
    // std::cout.tie(0);

    i64 t = 0;
    read(t);
    while (t--) solve();

    fwrite(obuf, 1, eop - obuf, stdout);

    return 0;
}
