#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int T;
string a, b;
int c1[26], c2[26];

signed main()
{
    ios::sync_with_stdio(false);
    cin >> T;
    while (T--)
    {
        cin >> a >> b;
        bool check = true;
        for (int i = 0; i < 26; i++)
            c1[i] = c2[i] = 0;
        for (int i = a.length() - 1; i >= 0; i--)
            c1[a[i] - 'a']++;
        for (int i = b.length() - 1; i >= 0; i--)
            c2[b[i] - 'a']++;
        for (int i = 0; i < 26; i++)
            if (abs(c1[i] - c2[i]) % 2)
            {
                check = false;
                break;
            }
        if (check)
            cout << 1;
        else
            cout << 0;
    }
    return 0;
}