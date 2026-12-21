#include <bits/stdc++.h>
using namespace std;

string a, b;
int T, A[40], B[40];

signed main()
{
	ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> T;
    while (T--)
    {
        cin >> a >> b;
        memset(A, 0, sizeof A);
        memset(B, 0, sizeof B);
        int x = a.size(), y = b.size();
        a = " " + a, b = " " + b;
        for (int i = 1; i <= x; i++)
        {
            A[int(a[i] - 'a' + 1)] ^= 1;
        }
        for (int i = 1; i <= y; i++)
        {
            B[int(b[i] - 'a' + 1)] ^= 1;
        }
        bool ans = 1;
        for (int i = 1; i <= 26; i++)
        {
            if (A[i] != B[i])
            {
                ans = 0;
                break;
            }
        }
        cout << ans;
    }
	return 0;
}