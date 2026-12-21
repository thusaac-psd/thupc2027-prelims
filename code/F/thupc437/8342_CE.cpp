#include<bits/stdc++.h>
#define int long long
using namespace std;
struct e{
    int o, x, y, z;
};
vector<e> p;
priority_queue<int> h[65][65];
int T, n, d, d1, d2, flag, a[200005], b[200005], c[200005];
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while (T--)
    {
        cin >> n;
        d = 0;
        d1 = 0;
        d2 = 0;
        flag = 0;
        p.clear();
        for (int i = 0; i <= 60; i++)
        {
            for (int j = 0; j <= 60; j++)
            {
                while (h[i][j].size())
                {
                    h[i][j].pop();
                }
            }
        }
        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
            d = d + a[i];
            b[i] = 0;
            c[i] = 0;
            while (a[i] % 2 == 0)
            {
                a[i] /= 2;
                b[i]++;
            }
            while (a[i] % 3 == 0)
            {
                a[i] /= 3;
                c[i]++;
            }
            h[b[i]][c[i]].push(i);
            if (i != 1 && a[i] != a[i - 1])
            {
                flag = 1;
            }
        }
        if (n == 1)
        {
            cout << "Yes\n";
            continue;
        }
        if (flag == 1)
        {
            cout << "No\n";
            continue;
        }
        if (d % a[1] != 0)
        {
            cout << "No\n";
            continue;
        }
        d = d / a[1];
        while (d % 2 == 0)
        {
            d /= 2;
            d1++;
        }
        while (d % 3 == 0)
        {
            d /= 3;
            d2++;
        }
        if (d != 1)
        {
            cout << "No\n";
            continue;
        }
        for (int j = 0; j <= d2; j++)
        {
            for (int i = 0; i <= d1; i++)
            {
                if (i == d1 &&j == d2) continue;
                if (i == d1){
                    if (h[i][j].size() % 3 != 0){
                        flag = 1;
                        break;
                    }
                    while (!h[i][j].empty()){
                        int a = h[i][j].top(); h[i][j].pop();
                        int b = h[i][j].top(); h[i][j].pop();
                        int c = h[i][j].top(); h[i][j].pop();
                        p.push_back({3,c,b,a});
                        h[i][j + 1].push(c);
                    }
                } else if (j == d2){
                    if (h[i][j].size() % 2 != 0){
                        flag = 1;
                        break;
                    }
                    while (!h[i][j].empty()){
                        int a = h[i][j].top(); h[i][j].pop();
                        int b = h[i][j].top(); h[i][j].pop();
                        p.push_back({2,b,a,0});
                        h[i + 1][j].push(b);
                    }
                } else{
                    int x, y, z;
                    if (h[i][j].size() % 2 == 1)
                    {
                        if (h[i][j].size() < 3){
                            flag = 1;
                            break;
                        }
                        x = h[i][j].top();
                        h[i][j].pop();
                        y = h[i][j].top();
                        h[i][j].pop();
                        z = h[i][j].top();
                        h[i][j].pop();
                        p.push_back({3, z, y, x});
                        h[i][j + 1].push(z);
                    }
                    while (h[i][j].size() >= 2)
                    {
                        x = h[i][j].top();
                        h[i][j].pop();
                        y = h[i][j].top();
                        h[i][j].pop();
                        p.push_back({2, y, x, 0});
                        h[i + 1][j].push(y);
                    }
                }
                if (flag) break;
            }
        }
        if (flag || h[d1][d2].size() != 1){
            coiut << "No\n";
            continue;
        }
        cout << "Yes\n";
        cout << p.size() << '\n';
        for (int i = 0; i < p.size(); i++)
        {
            cout << p[i].o << " " << p[i].x << " " << p[i].y;
            if (p[i].o == 3)
            {
                cout << " " << p[i].z;
            }
            cout << "\n";
        }
    }
    return 0;
}