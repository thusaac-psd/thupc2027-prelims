#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    if (n % 2 == 1)
        n++;
    cout << n / 2 << endl;
    cout << 1 << " " << n / 2 << endl;
    for (int i = 1; i < n / 2; i++)
        cout << 1 + i << " " << n - i << endl;
    string s;
    cin >> s;
    if (s[0] == '1')
    {
        int cnt = 0;
        for (int i = 1; i < s.length(); i++)
        {
            if (s[i] == '1')
                cnt++;
        }
        cout << cnt + 1 << endl;
    }
    else
    {
        int cnt = 0;
        for (int i = 1; i < s.length(); i++)
        {
            if (s[i] == '1')
                cnt++;
        }
        cout << n - cnt << endl;
    }
    return 0;
}