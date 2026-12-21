/*
 __                          ______   __  __      ______   _____    ______
/\ \         __             /\  _  \ /\ \/\ \    /\__  _\ /\  __`\ /\__  _\
\ \ \___    /\_\     ____   \ \ \L\ \\ \ \/'/'   \/_/\ \/ \ \ \/\ \\/_/\ \/
 \ \  _ `\  \/\ \   /',__\   \ \  __ \\ \ , <       \ \ \  \ \ \ \ \  \ \ \
  \ \ \ \ \  \ \ \ /\__, `\   \ \ \/\ \\ \ \\`\      \_\ \__\ \ \_\ \  \_\ \__
   \ \_\ \_\ _\ \ \\/\____/    \ \_\ \_\\ \_\ \_\    /\_____\\ \_____\ /\_____\
    \/_/\/_//\ \_\ \\/___/      \/_/\/_/ \/_/\/_/    \/_____/ \/_____/ \/_____/
            \ \____/
             \/___/
*/

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

std::string a, b;

void sol() {
    std::cin >> a >> b;
    std::vector<int> cnt(26);
    for (char c : a) cnt[c - 'a'] ^= 1;
    for (char c : b) cnt[c - 'a'] ^= 1;
    std::cout << (*std::max_element(cnt.begin(), cnt.end()) == 0);
}

int main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int T = 1;
    std::cin >> T;
    while (T--) sol();

    return 0;
}
