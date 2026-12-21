#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 114;
int n, m;
int b[N], l[N], r[N];
char a[N];

signed main()
{
    cin >> n;
    if(n == 2)
    {
        cout << 1 << endl;
        cout << "1 1" << endl;
        bool f;
        cin >> f;
        if(f == 0)
            cout << 2 << endl;
        else
            cout << 1 << endl;
        return 0;
    }
    if(n == 3)
    {
        cout << 2 << endl;
        cout << "1 1" << endl;
        cout << "2 2" << endl;
        char c1, c2;
        cin >> c1 >> c2;
        if(c1 == '1')
            cout << 1 << endl;
        else if(c2 == '1')
            cout << 2 << endl;
        else
            cout << 3 << endl;
        return 0;
    }
    if(n == 4)
    {
        cout << 2 << endl;
        cout << "1 2" << endl;
        cout << "2 3" << endl;
        char c1, c2;
        cin >> c1 >> c2;
        if(c1 == '0' && c2 == '0')
            cout << 4 << endl;
        else if(c1 == '1' && c2 == '0')
            cout << 1 << endl;
        else if(c1 == '0' && c2 == '1')
            cout << 3 << endl;
        else if(c1 == '1' && c2 == '1')
            cout << 2 << endl;
        return 0;
    }
    m = (n + 1) / 2;
    cout << m << endl;
    for(int i = 1; i <= n; i = i + 1)
        b[i] = 1;
    for(int i = 1; i <= m; i = i + 1)
    {
        if(i * 2 + 1 <= n)
            l[i] = i * 2 - 1, r[i] = i * 2 + 1;
        else if(n % 2 == 1)
            l[i] = 2,
            r[i] = n - 1;
        else
            l[i] = 2,
            r[i] = n - 2;
        cout << l[i] << " " << r[i] << endl;
    }
    for(int i = 1; i <= m; i = i + 1)
        cin >> a[i];
    for(int i = 1; i <= m; i = i + 1)
    {
        if(a[i] == '0')
            for(int j = l[i]; j <= r[i]; j = j + 1)
                b[j] = 0;
        else
            for(int j = 1; j <= n; j = j + 1)
                if(!(l[i] <= j && j <= r[i]))
                    b[j] = 0;
    }
    for(int i = 1; i <= n; i = i + 1)
    {
        if(b[i] == 1)
            cout << i << endl;
    }
    return 0;
}