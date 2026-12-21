#include <bits/stdc++.h>

using namespace std;

namespace SpadeZ
{
vector<int> calc(const string& s)
{
    vector<int> cnt(26);
    for (int i = 0; i < s.size(); i++)
        cnt[s[i] - 'a'] ^= 1;
    return cnt;
}

int main()
{
    string a, b;
    cin >> a >> b;
    cout << (calc(a) == calc(b));
    return 0;
}
} // namespace SpadeZ

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--)
        SpadeZ::main();
    return 0;
}
