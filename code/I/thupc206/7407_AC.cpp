#include <bits/stdc++.h>
using namespace std;
template <typename T>
inline void _db(T x) { cerr << " {" << x << "}"; }
template <typename T, typename... Args>
inline void _db(T x, Args... temps) { _db(x), _db(temps...); }
#define de(...) cerr << "(l" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 1e5 + 5;
typedef long long ll;

struct node
{
    ll x, y;
    node() {}
    node(ll x, ll y) : x(x), y(y) {}
    node neg() { return node(-x, -y); }
    bool operator==(const node &o) const { return x == o.x && y == o.y; }
};
array<node, 3> a, b;
node operator-(const node &a, const node &b)
{
    return node(a.x - b.x, a.y - b.y);
}
node operator+(const node &a, const node &b)
{
    return node(a.x + b.x, a.y + b.y);
}
ll operator*(const node &a, const node &b)
{
    return a.x * b.y - a.y * b.x;
}

bool check(node u, node p, node q)
{
    ll d = p * q;
    if (d != 0)
        return (u * q % d == 0) && (p * u % d == 0);
    node np = (p.x || p.y) ? p : q;
    if (np.x == 0 && np.y == 0)
        return u.x == 0 && u.y == 0;
    if (u * np != 0)
        return false;
    if (p.x || q.x)
    {
        ll g = __gcd(p.x, q.x);
        return u.x % g == 0;
    }
    else
    {

        ll g = __gcd(p.y, q.y);
        return u.y % g == 0;
    }
}

void Main()
{
    for (int i = 0; i < 3; i++)
        cin >> a[i].x >> a[i].y;
    for (int i = 0; i < 3; i++)
        cin >> b[i].x >> b[i].y;
    node ua = a[1] - a[0];
    node va = a[2] - a[0];
    vector<pair<node, node>> t;
    t.emplace_back(ua, va);
    int i = 0;
    while (i < (int)t.size())
    {
        auto [x, y] = t[i];
        ++i;
        auto s1 = make_pair(y - x, y);
        auto s2 = make_pair(x, x - y);
        if (find(t.begin(), t.end(), s1) == t.end())
            t.emplace_back(s1);
        if (find(t.begin(), t.end(), s2) == t.end())
            t.emplace_back(s2);
    }
    bool flag = 0;
    node u = b[1] - b[0];
    node v = b[2] - b[0];
    for (auto [x, y] : t)
    {
        if (u.x == x.x && u.y == x.y && v.x == y.x && v.y == y.y)
        {
            flag = 1;
            break;
        }
    }
    if (flag == 0)
    {
        cout << "No\n";
        return;
    }
    if (check(b[0] - a[0], ua + va, node(2 * va.x - ua.x, 2 * va.y - ua.y)))
        cout << "Yes\n";
    else
        cout << "No\n";
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int TaskCnt = 1;
    cin >> TaskCnt;
    while (TaskCnt--)
        Main();

    return 0;
}