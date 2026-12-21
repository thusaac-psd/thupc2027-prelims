#include <bits/extc++.h>

namespace ripple {

using u32 = uint32_t;
using str = std::string;
using std::cin, std::cout;

u32 t, n;
str s;
bool rev;
std::vector<u32> ans;

u32 index(u32 idx) { return rev ? n - 1 - idx : idx; }
void add(std::initializer_list<u32> mvs) { for (u32 x : mvs) ans.push_back(index(x)); }

void solve() {
    for (cin.tie(0)->sync_with_stdio(0), cin >> t; t-- && cin >> n >> s; cout << '\n', rev = 0) {
        if (n == 1) {
            cout << "0\n\0-1" + 3 * (s[0] ^ 48);
            continue;
        }
        u32 i = 1;
        for (; i < n && (s[i] ^ s[i - 1] || i + 1 < n && s[i] ^ s[i + 1]); ++i);
        if (i ^ n ?: i = 0, !i && s[0] ^ s[1]) {
            cout << -1;
            continue;
        }
        if (s[i] == '1') add({i});
        for (u32 l = std::max<u32>(1, i) - 1, r = std::min(n, i + 2); l || r < n;)
            if (bool is2 = r + 1 < n && s[r + 1] & 1; l && ~s[l - 1] & 1) --l;
            else if (r < n && ~s[r] & 1) ++r;
            else if (r == n) std::reverse(s.begin(), s.end()), rev = 1, r = n - l, l = 0;
            else if (l && is2) add({l + 1, l, r}), --l, r += 2;
            else if (l && (l == 1 || s[l - 2] & 1)) add({r - 2, l - 1, r - 1}), l = std::max<u32>(2, l) - 2, ++r;
            else if (l) add({l + 1, l}), --l, s[--r] = 49;
            else if (!is2) add({r - 2, r - 1}), ++r;
            else if (r + 2 < n && s[r + 2] & 1) add({r + 1}), r += 3;
            else add({r != 2, r, 0}), r += 2;
        for (n = ans.size(), cout << n << '\n'; n--; cout << ++ans.back() << ' ', ans.pop_back());
    }
}

} // namespace ripple

int main() { ripple::solve(); }