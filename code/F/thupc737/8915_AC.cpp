#include <bits/stdc++.h>
using namespace std;

#define EOL '\n'
#define int long long
#define double long double
#define sqrt sqrtl

struct Answer
{
    int a, b, c;
    Answer(int A = -1, int B = -1, int C = -1): a(A), b(B), c(C) {}
};

int a[200010];
vector<int> cnt[110][110];

pair<pair<int, int>, int> dv(int x)
{
    int cnt1 = 0, cnt2 = 0;
    while (!(x & 1))
    {
        ++cnt1;
        x >>= 1;
    }
    while (!(x % 3))
    {
        ++cnt2;
        x /= 3;
    }
    return make_pair(make_pair(cnt1, cnt2), x);
}

void solve()
{
    int n, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    int g = s;
    for (int i = 1; i <= n; ++i)
    {
        if (s % a[i])
        {
            cout << "No" << EOL;
            return;
        }
        pair<pair<int, int>, int> pr = dv(s / a[i]);
        if (pr.second != 1)
        {
            cout << "No" << EOL;
            return;
        }
        g = __gcd(g, a[i]);
    }
    s /= g;
    for (int i = 1; i <= n; ++i)
    {
        a[i] /= g;
    }
    pair<pair<int, int>, int> pr = dv(s);
    int r = pr.first.first + 1, c = pr.first.second + 1;
    for (int i = 1; i <= r; ++i)
    {
        for (int j = 1; j <= c; ++j)
        {
            cnt[i][j].clear();
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        pr = dv(a[i]);
        cnt[pr.first.first + 1][pr.first.second + 1].push_back(i);
    }
    vector<Answer> vec;
    for (int i = 1; i < r; ++i)
    {
        for (int j = c; j >= 1; --j)
        {
            while (cnt[i][j].size() >= 2)
            {
                int id1 = cnt[i][j].back();
                cnt[i][j].pop_back();
                int id2 = cnt[i][j].back();
                cnt[i][j].pop_back();
                vec.push_back(Answer(id1, id2, -1));
                cnt[i + 1][j].push_back(min(id1, id2));
            }
            if (!cnt[i][j].empty())
            {
                int mg1 = cnt[i][j].back();
                cnt[i][j].pop_back();
                int need = 1, p = -1;
                for (int k = j - 1; k >= 1; --k)
                {
                    need *= 3;
                    if (cnt[i][k].size() >= need)
                    {
                        p = k;
                        break;
                    }
                    need -= cnt[i][k].size();
                }
                if (p == -1)
                {
                    cout << "No" << EOL;
                    return;
                }
                while (need)
                {
                    int a = cnt[i][p].back();
                    cnt[i][p].pop_back();
                    int b = cnt[i][p].back();
                    cnt[i][p].pop_back();
                    int c = cnt[i][p].back();
                    cnt[i][p].pop_back();
                    vec.push_back(Answer(a, b, c));
                    cnt[i][p + 1].push_back(min(min(a, b), c));
                    need -= 3;
                }
                for (int k = p + 1; k < j; ++k)
                {
                    while (!cnt[i][k].empty())
                    {
                        int a = cnt[i][k].back();
                        cnt[i][k].pop_back();
                        int b = cnt[i][k].back();
                        cnt[i][k].pop_back();
                        int c = cnt[i][k].back();
                        cnt[i][k].pop_back();
                        vec.push_back(Answer(a, b, c));
                        cnt[i][k + 1].push_back(min(min(a, b), c));
                    }
                }
                int mg2 = cnt[i][j].back();
                cnt[i][j].pop_back();
                vec.push_back(Answer(mg1, mg2, -1));
                cnt[i + 1][j].push_back(min(mg1, mg2));
            }
        }
    }
    for (int j = 1; j < c; ++j)
    {
        if (cnt[r][j].size() % 3)
        {
            cout << "No" << EOL;
            return;
        }
        while (!cnt[r][j].empty())
        {
            int a = cnt[r][j].back();
            cnt[r][j].pop_back();
            int b = cnt[r][j].back();
            cnt[r][j].pop_back();
            int c = cnt[r][j].back();
            cnt[r][j].pop_back();
            vec.push_back(Answer(a, b, c));
            cnt[r][j + 1].push_back(min(min(a, b), c));
        }
    }
    cout << "Yes" << EOL;
    cout<<vec.size()<<EOL;
    for (Answer ans: vec)
    {
        int a = ans.a, b = ans.b, c = ans.c;
        if (c == -1)
        {
            cout << "2 " << min(a, b) << " " << max(a, b) << EOL;
        }
        else
        {
            cout << "3 " << min(min(a, b), c) << " " << a + b + c - min(min(a, b), c) - max(max(a, b), c) << " " << max(max(a, b), c) << EOL;
        }
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int T;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}
