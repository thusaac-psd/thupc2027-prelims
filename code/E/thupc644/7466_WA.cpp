#include <bits/stdc++.h>
using namespace std;

signed main()
{
    int n; cin >> n;

    int m = (n+1)/2;
    vector<pair<int,int>> res;
    int l = 1,r = m;
    for(int i = 0; i < m; i++)
    {
        res.push_back({l+i,r+i});
    }

    cout << m << endl;
    for(int i = 0; i < m; i++)
    {
        cout << res[i].first << " " << res[i].second << endl;
    }

    string s; cin >> s;

    int cnt = count(s.begin(),s.end(),'1');
    if(cnt == 0) cout << n << endl;
    else if(cnt == m) cout << m << endl;
    else
    {
        if(s[0] == '1')
        {
            for(int i = m-1; i >= 0; i--)
            {
                if(s[i] == '1') 
                {
                    cout << i+1 << endl;
                    break;
                }
            }
        }
        else
        {
            for(int i = 0; i < m; i++)
            {
                if(s[i] == '1')
                {
                    cout << i+1 << endl;
                    break;
                }
            }
        }
    }

    return 0;
}