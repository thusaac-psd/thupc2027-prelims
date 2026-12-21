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
    int fst = -1,lst = -1;
    for(int k = 0; k < m; k++)
    {
        if(s[k] == '1')
        {
            if(fst == -1) fst = k;
            lst = k;
        }
    }
    int p;
    if(fst == -1) p = n;
    else if(fst == 0 && lst == m - 1) p = m;
    else if(fst == 0) p = lst + 1;
    else
    {
        p = fst + m;
    }
    cout << p << endl;
    cout.flush();
    return 0;
}