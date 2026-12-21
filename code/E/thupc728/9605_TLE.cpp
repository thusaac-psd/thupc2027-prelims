#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    cout.flush();
    for(int k = 0; k < m; k++)
    {
        int l = k + 1,r = k + m;
        if(r > n) r = n;
        cout << l << " " << r << endl;
        cout.flush();
    }
    string s;
    cin >> s;
    int p = 1;
    for(int i = 1; i <= n; i++)
    {
        bool f = 1;
        for(int k = 0; k < m; k++)
        {
            int l = k + 1,r = k + m;
            if(r > n) r = n;
            bool in = (i >= l && i <= r);
            if((s[k] == '1') != in)
            {
                f = 0;
                break;
            }
        }
        if(f)
        {
            p = i;
            break;
        }
    }
    cout << p << endl;
    cout.flush();
    return 0;
}