#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
template <typename T>
inline void rd(T &x) {
    x = 0;
    int f = 1;
    char ch = getchar();
    while (ch < 48 || ch > 57) {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while (ch >= 48 && ch <= 57)
        x = (x << 3) + (x << 1) + (ch ^ 48), ch = getchar();
    x *= f;
}
template<typename T>
inline void wt(T x) {
    if (x < 0) putchar('-'), x = -x;
    if (x > 9) wt(x / 10);
    putchar(x % 10 ^ 48);
}
template<typename T>
inline void wt(T x, char ch) {
    wt(x), putchar(ch);
}
const int N = 105;
int T, f[N];
string a, b;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while(T--) {
        cin >> a >> b;
        for(int i = 0; i < a.size(); i++)
            f[a[i] - 'a'] ^= 1;
        for(int i = 0; i < b.size(); i++)
            f[b[i] - 'a'] ^= 1;
        bool flag = 0;
        for(int i = 0; i < 26; i++) {
            if(f[i] != 0) {
                flag = 1;
                break;
            }
        }
        if(flag == 0) cout << 1;
        else cout << 0;
        for(int i = 0; i < 26; i++) f[i] = 0;
    }
    return 0;
}