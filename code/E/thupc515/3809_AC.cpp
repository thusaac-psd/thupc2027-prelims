#include <bits/stdc++.h>
#define ll long long

using namespace std;

int n;
vector<pair<int, int>> now, nxt, ans;

void work()
{
    scanf("%d", &n);
    now.push_back({1, n});

    while (1)
    {
        nxt.clear();
        for (auto i : now)
        {
            int l = i.first, r = i.second;

            if (l == r)
            {
                continue;
            }

            int m = (l + r) >> 1;

            nxt.push_back({l, m});
            nxt.push_back({m + 1, r});
        }

        now.clear();
        for (auto i : nxt)
        {
            now.push_back(i);
        }

        if (now.empty())
        {
            break;
        }

        int l = now.size();
        int i = 1;

        while (i < l)
        {
            if (i + 1 < l)
            {
                pair<int, int> tmp = {now[i].first, now[i + 1].second};
                ans.push_back(tmp);

                i += 4;
            }
            else
            {
                pair<int, int> tmp = {now[i].first, now[i].second};
                ans.push_back(tmp);

                i += 2;
            }
        }
    }

    printf("%d\n", ans.size());
    for (auto i : ans)
    {
        printf("%d %d\n", i.first, i.second);
    }
    fflush(stdout);

    int l = 1, r = n;

    for (int i = 0; i < ans.size(); ++i)
    {
        char c = getchar();
        while (c <= 32)
        {
            c = getchar();
        }

        if (c == '1')
        {
            l = max(l, ans[i].first);
            r = min(r, ans[i].second);
        }
        else
        {
            if (ans[i].first >= l && ans[i].first <= r)
            {
                r = min(r, ans[i].first - 1);
            }
            if (ans[i].second >= l && ans[i].second <= r)
            {
                l = max(l, ans[i].second + 1);
            }
        }
    }

    printf("%d\n", l);
    fflush(stdout);
}

int _;

int main()
{
    // scanf("%d", &_);
    _ = 1;

    while (_--)
    {
        work();
    }

    return 0;
}