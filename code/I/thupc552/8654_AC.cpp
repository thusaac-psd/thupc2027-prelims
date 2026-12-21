#include <iostream>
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
	vec operator-() { return {-x, -y}; }
    ll operator*(vec a) { return x * a.x + y * a.y; }
    ll operator^(vec a) { return x * a.y - y * a.x; }
    bool operator==(vec a) { return x == a.x && y == a.y; }
    bool operator!=(vec a) { return (x != a.x || y != a.y); }
};
void solve()
{
    vec p[3], q[3];
	cin >> p[0].x >> p[0].y >> p[1].x >> p[1].y >> p[2].x >> p[2].y >> q[0].x >> q[0].y >> q[1].x >> q[1].y >> q[2].x >> q[2].y;
	vec u = p[1] - p[0], v = p[2] - p[0];
	
	vec w = q[1] - p[1];
	ll smb = u ^ v, pa = w ^ v, pb = u ^ w;
	if (pa % smb || pb % smb) {
		cout << "No\n";
		return;
	}
	pa /= smb, pb /= smb;
	if ((pa - pb) % 3) {
		cout << "No\n";
		return;
	}

	// v = u - v
	// u = v - u = -v
	// v = u - v = -u
	// u = v - u = v - u
	// v = u - v = v
	// u = v - u = u
	bool flag = false;
	for (int i = 0; i < 6; ++i) {
		if (i & 1) {
			u = v - u;
		} else {
			v = u - v;
		}
		if (u == q[1] - q[0] && v == q[2] - q[0]) {
			flag = true;
			break;
		}
	}
	if (!flag) {
		cout << "No\n";
		return;
	}

	cout << "Yes\n";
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
