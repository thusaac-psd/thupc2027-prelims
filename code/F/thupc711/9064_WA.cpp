#include <bits/stdc++.h>
using namespace std;

struct o
{
    int a, b, c, d;
};

bool f(long long a, long long b)
{
    if (a > b || b % a != 0)
    {
        return false;
    }

    long long c = b / a;
    while (c % 2 == 0)
    {
        c /= 2;
    }
    while (c % 3 == 0)
    {
        c /= 3;
    }
    return c == 1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;

        map<long long, set<int>> m;
        long long s = 0;
        for (int i = 1; i <= n; i++)
        {
            long long x;
            cin >> x;
            m[x].insert(i);
            s += x;
        }

        o *r = new o[n];
        int k = 0;
        bool b = true;
        bool g = false;

        while (!m.empty())
        {
            map<long long, set<int>>::iterator it = m.begin();
            long long x = it->first;
            set<int> c;
            c.swap(it->second);
            m.erase(it);

            long long z = c.size();

            if (x == s)
            {
                if (z != 1 || !m.empty())
                {
                    b = false;
                }
                else
                {
                    g = true;
                }
                break;
            }

            if (z < 2 || s % x != 0)
            {
                b = false;
                break;
            }

            long long v = s / x;
            int i = 0, j = 0;
            while (v % 2 == 0)
            {
                v /= 2;
                i++;
            }
            while (v % 3 == 0)
            {
                v /= 3;
                j++;
            }
            if (v != 1)
            {
                b = false;
                break;
            }

            bool d = f(2 * x, s);
            bool e = f(3 * x, s);

            long long u = -1, w = -1;
            for (long long q = z % 2; q <= z / 3; q += 2)
            {
                long long p = (z - 3 * q) / 2;
                if (p > 0 && !d)
                {
                    continue;
                }
                if (q > 0 && !e)
                {
                    continue;
                }
                if (u == -1)
                {
                    u = q;
                }
                w = q;
            }

            if (u == -1)
            {
                b = false;
                break;
            }

            long long q;
            if (i > j)
            {
                q = u;
            }
            else if (j > i)
            {
                q = w;
            }
            else
            {
                q = u;
            }

            long long p = (z - 3 * q) / 2;

            while (p > 0)
            {
                set<int>::iterator a = c.begin();
                int h = *a;
                c.erase(a);

                a = c.begin();
                int l = *a;
                c.erase(a);

                r[k].a = h;
                r[k].b = l;
                r[k].c = 0;
                r[k].d = 2;
                k++;

                m[2 * x].insert(h);
                p--;
            }

            while (q > 0)
            {
                set<int>::iterator a = c.begin();
                int h = *a;
                c.erase(a);

                a = c.begin();
                int l = *a;
                c.erase(a);

                a = c.begin();
                int v = *a;
                c.erase(a);

                r[k].a = h;
                r[k].b = l;
                r[k].c = v;
                r[k].d = 3;
                k++;

                m[3 * x].insert(h);
                q--;
            }
        }

        if (!b || !g)
        {
            cout << "No\n";
        }
        else
        {
            cout << "Yes\n";
            cout << k << "\n";
            for (int i = 0; i < k; i++)
            {
                cout << r[i].d << " " << r[i].a << " " << r[i].b;
                if (r[i].d == 3)
                {
                    cout << " " << r[i].c;
                }
                cout << "\n";
            }
        }

        delete[] r;
    }
    return 0;
}