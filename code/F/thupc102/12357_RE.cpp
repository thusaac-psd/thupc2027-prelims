#include<bits/stdc++.h>
using namespace std;
// typedef long long int;
#define int long long

typedef __int128 i128;

const int N = 100;

int c[N][N];
int cnt[N][N];
int r2[N][N];
int r3[N][N];

vector<int> e[N][N];


int n;
int a[N];

void Sol()
{
    cin >> n;

    int S = 0;

    for(int i(1); i <= n; ++i)
        cin >> a[i], S += a[i];

    int tmp = S;

    int A , B;
    A = B = 0;

    while(tmp % 2 == 0)tmp /= 2, A++;
    while(tmp % 3 == 0)tmp /= 3, B++;

    int U = tmp;

    for(int p(0); p <= A; ++p)
    {
        for(int q(0); q <= B; ++q)
        {
            c[p][q] = cnt[p][q] = r2[p][q] = r3[p][q] = 0;
            e[p][q].clear();
        }
    }

    bool ok = 1;

    for(int i(1); i <= n; ++i)
    {
        int v = a[i];

        int x = 0, y = 0;

        while(v % 2 == 0)v /= 2, x++;
        while(v % 3 == 0)v /= 3, y++;

        if(v != U || x > A || y > B){ok = 0;break;}

        // int p = A - x, q = B - y;

        // if(p < 0 || q < 0){ok = 0;break;}

        c[x][y] ++;
        e[x][y].emplace_back(i);
    }

    if(!ok)return cout << "No\n", void();

    for(int p(0); p <= A && ok; p++)
        for(int q(0); q <= B && ok; q++)
            cnt[p][q] = c[p][q];

    for(int p(0); p <= A && ok; p++)
        for(int q(0); q <= B && ok; q++)
        {
            if(p == A && q == B)continue;

            int cur = cnt[p][q];

            if(cur == 0)continue;
            if(cur == 1){ok = 0;break;}

            if(q == B)
            {
                // if(cur % 2 != 0){ok = 0;break;}
                r2[p][q] = cur / 2;
                r3[p][q] = 0;
            }
            else if(p == A)
            {
                // if(cur % 3 == 0){ok = 0;break;}
                r2[p][q] = 0;
                r3[p][q] = cur / 3;
            }
            else
            {
                int b = cur / 3;

                if((b & 1) != (cur & 1))b--;

                if(b < 0){ok = 0;break;}
            
                int re = cur - b * 3;

                if(re < 0 || (re & 1)){ok = 0;break;}

                r2[p][q] = re / 2;
                r3[p][q] = b;
            }

            if(r2[p][q] > 0 && p + 1 <= A)
                cnt[p + 1][q] += r2[p][q];
            if(r3[p][q] > 0 && q + 1 <= B)
                cnt[p][q + 1] += r3[p][q];
        }

    if(!ok || cnt[A][B] != 1)return cout << "No\n", void();

    vector<vector<int>> op;

    for(int p(0); p <= A; ++p)
        for(int q(0); q <= B; ++q)
        {
            if(p == A && q == B)continue;

            for(int t(0); t < r2[p][q]; ++t)
            {
                vector<int> s(2);
                s[0] = e[p][q].back();
                e[p][q].pop_back();
                s[1] = e[p][q].back();
                e[p][q].pop_back();

                int mn = min(s[0], s[1]);
                op.emplace_back(s);
                e[p + 1][q].emplace_back(mn);
            }

            for(int t(0); t < r3[p][q]; ++t)
            {
                vector<int> s(3);

                for(int k(0); k < 3; ++k)
                {
                    s[k] = e[p][q].back();
                    e[p][q].pop_back();
                }
                int mn = min({s[0], s[1], s[2]});

                op.emplace_back(s);
                e[p][q + 1].emplace_back(mn);
            }
        }

    cout << "Yes\n";
    cout << op.size() << '\n';

    for(auto v : op)
    {
        cout << v.size();
        for(int x : v)cout << ' '<< x ;
        cout << '\n';
    }
}

signed main()
{
    cin.tie(0) -> ios::sync_with_stdio(false);

    int T;
    cin >> T;

    while(T--)Sol();

}