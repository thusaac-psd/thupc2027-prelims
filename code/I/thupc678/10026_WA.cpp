#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
#define ll long long
#define ull unsigned long long
#define ui unsigned int
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
typedef pair<ll, ll> pll;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define lid (id << 1)
#define rid (id << 1 | 1)
namespace Pinball{
	struct node{
		ll x, y;
		node(){}
		node(ll a, ll b) : x(a), y(b) {}
		node operator +(const node & a){
			return {x + a.x, y + a.y};
		}
		node operator -(const node &a){
			return {x - a.x, y - a.y};
		}
		bool operator ==(const node &a){
			return (x == a.x && y == a.y);
		}
		void doit(const node &a, const node &b){
			x = a.x + b.x - x;
			y = a.y + b.y - y;
		}
	}a1, a2, a3, b1, b2, b3;
	// c.x * X + d.x * Y = b1.x
	// c.y * X + d.y * Y = b1.y
	void Purgatory(){
		cin >> a1.x >> a1.y;
		cin >> a2.x >> a2.y;
		cin >> a3.x >> a3.y;
		cin >> b1.x >> b1.y;
		cin >> b2.x >> b2.y;
		cin >> b3.x >> b3.y;
		a2 = a2 - a1;
		a3 = a3 - a1;
		b1 = b1 - a1;
		b2 = b2 - a1;
		b3 = b3 - a1;
		a1 = {0, 0};
		node c = a2 + a2 + a2, d = a2 + a3;
		if (!c.x){
			if (b1.x % d.x){
				cout << "No\n";
				return;
			}
			ll Y = b1.x / d.x;
			ll t1 = b1.y - Y * d.y, t2 = c.y;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
		}
		else if (!d.x){
			if (b1.x % c.x){
				cout << "No\n";
				return;
			}
			ll X = b1.x / c.x;
			ll t1 = b1.y - X * c.y, t2 = d.y;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
		}
		else if (!c.y){
			if (b1.y % d.y){
				cout << "No\n";
				return;
			}
			ll Y = b1.y / d.y;
			ll t1 = b1.x - Y * d.x, t2 = c.x;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
		}
		else if (!d.y){
			if (b1.y % c.y){
				cout << "No\n";
				return;
			}
			ll X = b1.y / c.y;
			ll t1 = b1.x - X * c.x, t2 = d.x;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
		}
		else{
			// c (3, 0) d (1, 1)
			ll t1 = b1.y * d.x - b1.x * d.y;
			ll t2 = d.x * c.y - c.x * d.y;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
			ll X = t1 / t2;
			t1 = b1.x - X * c.x;
			t2 = d.x;
			if (t1 % t2){
				cout << "No\n";
				return;
			}
		}
		b2 = b2 - b1;
		b3 = b3 - b1;
		b1 = {0, 0};
		for (int i = 1;i <= 20;i++){
			if (a2 == b2 && a3 == b3){
				cout << "Yes\n";
				return;
			}
			if (i & 1) a2.doit(a1, a3);
			else a3.doit(a1, a2);
		}
		cout << "No\n";
	}
}
/*
a = c.x, b = d.x
c = c.y, d = d.y
X * a + Y * b = b1.x
X * c + Y * d = b1.y

Y = (b1.x - X * a) / b
Y = (b1.x - X * c.x) / d.x
X * c + (b1.x - X * a) / b * d = b1.y
X * c - X * a / b * d = b1.y - b1.x / b * d
X = (b1.y - b1.x / b * d) / (c - a * d /  b)
X = (b1.y * b - b1.x * d) / (c * b - a * d)
X = (b1.y * d.x - b1.x * d.y) / (d.x * c.y - c.x * d.y)
*/
signed main(){
	cin.tie(0)->sync_with_stdio(false);
	int T = 1, c;
	cin >> T;
	while (T--) Pinball::Purgatory();
	return 0; 
}