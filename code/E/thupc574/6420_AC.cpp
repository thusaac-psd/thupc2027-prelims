#include <bits/stdc++.h>

using namespace std;

namespace SpadeZ
{
int main()
{
    int n;
    cin >> n;
    cout << (n + 1) / 2 << endl;
    for (int i = 1, j = n / 2; i <= (n + 1) / 2; i++, j++)
        cout << i << ' ' << j << endl;
    string s;
    cin >> s;
    if (all_of(s.begin(), s.end(), [](char c) { return c == '0'; }))
        cout << n << endl;
    else if (all_of(s.begin(), s.end(), [](char c) { return c == '1'; }))
        cout << (n + 1) / 2 << endl;
    else if (s[0] == '0')
    {
        for (int i = 1; i < s.size(); i++)
            if (s[i] == '1')
            {
                cout << i + n / 2 << endl;
                break;
            }
    }
    else
    {
        for (int i = 1; i < s.size(); i++)
            if (s[i] == '0')
            {
                cout << i << endl;
                break;
            }
    }
    return 0;
}
} // namespace SpadeZ

int main()
{
    // cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    // cin >> T;
    while (T--)
        SpadeZ::main();
    return 0;
}
