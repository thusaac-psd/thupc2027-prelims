#include <bits/stdc++.h>

void cclve() {
    std::string s, t;
    std::cin >> s >> t;

    std::array<int, 26> cntS = {}, cntT = {};
    for (char ch : s) cntS[ch - 'a'] ^= 1;
    for (char ch : t) cntT[ch - 'a'] ^= 1;

    std::cout << (cntS == cntT ? 1 : 0);
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
    int T_T = 1;
    for (std::cin >> T_T; T_T--; cclve());
}