#include <iostream>
#include <cstdio>
#include <cstring>
#include <cmath>

using namespace std;

const int N = 2e5 + 10;
int n, m;
string ans;

int main()
{
    cin >> n;
    m = n / 2 + (n & 1);
    cout << m << endl;
    fflush(stdout);
    for(int i = 1;i <= m; ++ i)
    {
        int l = i, r = min(n, i + m - 1);
        cout << l << " " << r << endl;
        fflush(stdout);
    }
    cin >> ans;
    bool vis = true;
    for(int i = 0;i < m; ++ i)
        if(ans[i] == '0') vis = false;
    int p = n;
    if(vis) p = m;
    for(int i = 1;i < m; ++ i)
    {
        if(ans[i] == '1' && ans[i - 1] == '0')
        {
            p = i + m;
            break;
        }
        else if(ans[i] == '0' && ans[i - 1] == '1')
        {
            p = i;
            break;
        }
    }
    cout << p;
    fflush(stdout);
    return 0;
}