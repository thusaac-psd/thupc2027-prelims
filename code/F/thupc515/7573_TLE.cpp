#include <bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 1e6 + 9;

ll gcd(ll a, ll b)
{
    if (b == 0)
    {
        return a;
    }
    return gcd(b, a % b);
}

int n;
ll a[N];

int nn, mm;
int cnt[109][109], down[109][109];

int id;
map<pair<int, int>, int> mp;
queue<int> q[N];

struct node
{
    int x, y, z;
};
vector<node> ans;

void work()
{
    scanf("%d", &n);
    ll d = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", a + i);
        d = gcd(d, a[i]);
    }

    for (int i = 0; i <= 70; ++i)
    {
        for (int j = 0; j <= 70; ++j)
        {
            cnt[i][j] = 0;
            down[i][j] = 0;
        }
    }

    while (id > 0)
    {
        while (!q[id].empty())
        {
            q[id].pop();
        }

        --id;
    }
    mp.clear();

    ll sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        a[i] /= d;
        sum += a[i];
        ll tmp = a[i];

        int cnt2 = 0;
        while (tmp % 2 == 0)
        {
            tmp /= 2;
            ++cnt2;
        }

        int cnt3 = 0;
        while (tmp % 3 == 0)
        {
            tmp /= 3;
            ++cnt3;
        }

        if (tmp > 1)
        {
            printf("No\n");
            return;
        }

        ++cnt[cnt3][cnt2];

        if (mp.find({cnt3, cnt2}) == mp.end())
        {
            mp[{cnt3, cnt2}] = ++id;
        }
        q[mp[{cnt3, cnt2}]].push(i);
    }

    int cnt2 = 0;
    while (sum % 2 == 0)
    {
        sum /= 2;
        ++cnt2;
    }

    int cnt3 = 0;
    while (sum % 3 == 0)
    {
        sum /= 3;
        ++cnt3;
    }

    if (sum > 1)
    {
        printf("No\n");
        return;
    }

    // for (int i = 0; i <= cnt3; ++i)
    // {
    //     for (int j = 0; j <= cnt2; ++j)
    //     {
    //         printf("%d ", cnt[i][j]);
    //     }
    //     printf("\n");
    // }

    for (int i = 0; i <= cnt3; ++i)
    {
        for (int j = 0; j <= cnt2; ++j)
        {
            if (mp.find({i, j}) == mp.end())
            {
                mp[{i, j}] = ++id;
            }
        }
    }

    ans.clear();
    for (int j = 0; j <= cnt2; ++j)
    {
        // printf("j=%d\n", j);
        // for (int i = 0; i <= cnt3; ++i)
        // {
        //     for (int j = 0; j <= cnt2; ++j)
        //     {
        //         printf("%d ", cnt[i][j]);
        //     }
        //     printf("\n");
        // }

        if (j == cnt2)
        {
            for (int i = 0; i < cnt3; ++i)
            {
                if (cnt[i][j] % 3 != 0)
                {
                    printf("No\n");
                    return;
                }

                down[i][j] += cnt[i][j] / 3;
                cnt[i + 1][j] += cnt[i][j] / 3;
            }
        }
        else
        {
            for (int i = cnt3; i >= 0; --i)
            {
                if (cnt[i][j] < 0)
                {
                    if (i == 0)
                    {
                        printf("No\n");
                        return;
                    }

                    int tmp = -cnt[i][j];
                    if (tmp > n)
                    {
                        printf("No\n");
                        return;
                    }

                    cnt[i][j] += tmp;
                    cnt[i - 1][j] -= tmp * 3;
                    down[i - 1][j] += tmp;
                }

                if (cnt[i][j] % 2 == 1)
                {
                    if (i == 0)
                    {
                        printf("No\n");
                        return;
                    }

                    cnt[i][j] += 1;
                    cnt[i - 1][j] -= 3;
                    down[i - 1][j] += 1;
                }

                int tmp = cnt[i][j] / 2;
                cnt[i][j] -= tmp * 2;
                cnt[i][j + 1] += tmp;
            }
        }
    }

    for (int j = 0; j <= cnt2; ++j)
    {
        for (int i = 0; i <= cnt3; ++i)
        {
            int id = mp[{i, j}];
            int nid = mp[{i + 1, j}];
            int mid = mp[{i, j + 1}];

            while (down[i][j])
            {
                int x = q[id].front();
                q[id].pop();
                int y = q[id].front();
                q[id].pop();
                int z = q[id].front();
                q[id].pop();

                q[nid].push(min(min(x, y), z));
                ans.push_back({x, y, z});

                --down[i][j];
            }

            if (j == cnt2 && i == cnt3)
            {
                break;
            }

            while (!q[id].empty())
            {
                int x = q[id].front();
                q[id].pop();
                int y = q[id].front();
                q[id].pop();

                q[mid].push(min(x, y));
                ans.push_back({x, y, 0});
            }
        }
    }

    printf("Yes\n");
    printf("%d\n", ans.size());
    for (auto i : ans)
    {
        if (i.z == 0)
        {
            printf("2 %d %d\n", i.x, i.y);
        }
        else
        {
            printf("3 %d %d %d\n", i.x, i.y, i.z);
        }
    }
}

int _;

int main()
{
    scanf("%d", &_);
    // _ = 1;

    while (_--)
    {
        work();
    }

    return 0;
}