#include <bits/stdc++.h>
using namespace std;
constexpr int MAX = 1e5 + 5;
constexpr int MOD = 1e9 + 7;
constexpr int INF = 0x3f3f3f3f;
using i64 = long long;
using u64 = unsigned long long;
using pii = pair <int, int>;
inline int read()
{
    int s = 0; int f = 1;
    char ch = getchar();
    while ((ch < '0' || ch > '9') && ch != EOF)
    {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9')
    {
        s = s * 10 + ch - '0';
        ch = getchar();
    }
    return s * f;
}
void solve()
{
    int n = read(), m = (n + 1) / 2;
    printf("%d\n", m);
    for (int i = 1; i <= m; ++i) printf("%d %d\n", i, i + m - 1);
    fflush(stdout);
    string str; cin >> str;
    int l = 1, r = n;
    str = '$' + str;
    if (str[1] == '1')
    {
        str += '0';
        for (int i = 1; i <= m + 1; ++i)
        {
            if (str[i] == '0') {printf("%d\n", i - 1); break;}
        }
    }
    else
    {
        str += '1';
        for (int i = 1; i <= m + 1; ++i)
        {
            if (str[i] == '1') {printf("%d\n", i + m - 1); break;}
        }
    }
    fflush(stdout);
}
int main()
{
    int t = 1;
    while (t--) solve();
    return 0;
}