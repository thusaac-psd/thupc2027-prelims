#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;

void CuteCube()
{
    int n;
    cin >> n;
    int cnt = (n + 1) / 2;
    vi A(cnt), B(cnt);
    iota(A.begin(), A.end(), 0);
    iota(B.begin(), B.end(), cnt - 1);
    if (n & 1)
    {
        B.back()--;
    }
    cout << cnt << endl;
    for (int i = 0; i < cnt; i++)
    {
        cout << A[i] + 1 << ' ' << B[i] + 1 << endl;
    }
    vi ok(n + 1);
    string rep;
    cin >> rep;
    for (int i = 0; i < cnt; i++)
    {
        int L = A[i], R = B[i];
        if (rep[i] == '1')
        {
            ok[L]++;
            ok[R + 1]--;
        }
        else
        {
            ok[0]++;
            ok[L]--;
            ok[R + 1]++;
            ok[n]--;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        ok[i] += ok[i - 1];
    }
    for (int i = 0; i < n; i++)
    {
        if (ok[i] == cnt)
        {
            cout << i + 1 << endl;
            return;
        }
    }
}

int main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while (t--)
    {
        CuteCube();
    }
}