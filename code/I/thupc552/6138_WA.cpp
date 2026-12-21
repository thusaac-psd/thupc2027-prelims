#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
#define int long long
struct vec
{
    ll x, y;
    vec(ll _x = 0, ll _y = 0) : x(_x), y(_y) {};
    void read() { cin >> x >> y; }
    int qx()
    { // 四一二三排序，按需修改
        if (x >= 0 && y >= 0)
            return 2;
        if (x < 0 && y >= 0)
            return 3;
        if (x < 0 && y < 0)
            return 4;
        if (x >= 0 && y < 0)
            return 1;
        return -1;
    }
    void print() { cerr << x << ' ' << y << '\n'; }
    bool operator<(vec a)
    {
        if (qx() != a.qx())
            return qx() < a.qx();
        else
        {
            ll p = x * a.y, q = y * a.x;
            if (p != q)
                return p > q;
            else if (a.y == 0)
                return abs(x) > abs(a.x);
            else
                return abs(y) > abs(a.y);
        }
    }
    ll len2() { return x * x + y * y; }
    vec operator*(ll k) { return {x * k, y * k}; }
    vec operator+(vec a) { return {x + a.x, y + a.y}; }
    vec operator-(vec a) { return {x - a.x, y - a.y}; }
    ll operator*(vec a) { return x * a.x + y * a.y; }
    ll operator^(vec a) { return x * a.y - y * a.x; }
    bool operator==(vec a) { return x == a.x && y == a.y; }
    bool operator!=(vec a) { return (x != a.x || y != a.y); }
};
void solve()
{
    vec p[6];
    for (int i = 0; i < 6; i++)
        p[i].read();
    vec d1 = p[1] - p[0];
    vec d2 = p[2] - p[0];
    if((d1^d2)<0)   {swap(p[1],p[2]);swap(p[4],p[5]);}
    d1=p[1]-p[0];
    d2=p[2]-p[0];
    vector<array<vec, 3>> tri = {{p[0], p[1], p[2]}, {p[0], p[1], (p[0] + p[1] - p[2])}};
    array<vec, 3> sec = {p[3], p[4], p[5]};
    int o = 0;
    for (auto t : tri)
    {
        vector<int> id = {0, 1, 2};
        bool done = false;
        while (1)
        {
            auto xl0 = sec[id[0]] - t[0];
            auto xl1 = sec[id[1]] - t[1];
            auto xl2 = sec[id[2]] - t[2];
            if (xl0 == xl1 && xl0 == xl2)
            {
                done = true;
                break;
            }
            if (!next_permutation(id.begin(), id.end()))
                break;
        }
        if (!done)
            continue;

        auto xl = sec[id[0]] - t[0];
        ll smb = 0;
        ll smk = 0;
        bool ok = false;
        if (d1.x != 0 && d1.y != 0)
        {
            smb = (d2.x * d1.y - d2.y * d1.x);
            smk = (xl.x * d1.y - xl.y * d1.x);
            ok = (smk % smb == 0);
        }
        else if (d1.x == 0)
        {
            ok = (xl.x % d2.x == 0);
            smb = d2.x;
            smk = xl.x;
        }
        else if (d1.y == 0)
        {
            ok = (xl.y % d2.y == 0);
            smb = d2.y;
            smk = xl.y;
        }
        if (ok)
        {
            ll pb = smk / smb;
            ll pa = (d1.x != 0 ? (xl.x - pb * d2.x) / d1.x : (xl.y - pb * d2.y) / d1.y);
            if (o == 0)
            {
                ll zy = ((-pa + pb) % 3 + 3) % 3;
                // cerr<<zy<<'\n';
                if (vector<int>{id[0], id[1], id[2]} == vector<int>{(3 - zy) % 3, (4 - zy) % 3, (5 - zy) % 3})
                {
                    cout << "Yes\n";
                    return;
                }
            }
            else
            {
                ll zy = ((-pa + pb) % 3 + 3) % 3;
                if (vector<int>{id[0], id[1], id[2]} == vector<int>{(zy) % 3, (1 + zy) % 3, (2 + zy) % 3})
                {
                    cout << "Yes\n";
                    return;
                }
            }
        }
        o++;
    }
    cout << "No\n";
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0);
    int _ = 1;
    cin >> _;
    while (_--)
        solve();
    return 0;
}
