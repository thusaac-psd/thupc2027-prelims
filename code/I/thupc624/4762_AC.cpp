#include<iostream>
#include<algorithm>
#define int long long
using namespace std;
typedef pair <int, int> pii;
int T, p[4];
pii a[4], b[4], d[4], e[4];
bool check(){
	pii w = b[1];
	pii x = a[1];
	pii y = {a[2].first + a[3].first - a[1].first , a[2].second + a[3].second - a[1].second};
	pii z = {2 * a[2].first - a[3].first , 2 * a[2].second - a[3].second};
	pii p = {y.first - x.first , y.second - x.second} , q = {z.first - x.first , z.second - x.second};
	pii r = {w.first - x.first , w.second - x.second};
	bool flag0 = (r.first * q.second - r.second * q.first) % (p.first * q.second - p.second * q.first) == 0;
	swap(p.first , p.second);swap(q.first , q.second);swap(r.first , r.second);
	bool flag1 = (r.first * q.second - r.second * q.first) % (p.first * q.second - p.second * q.first) == 0;
	return flag0 && flag1;
}
void solve(){
	for(int i = 1; i <= 3; ++i) cin >> a[i].first >> a[i].second;
	for(int i = 1; i <= 3; ++i) cin >> b[i].first >> b[i].second;
	d[1] = {a[2].first - a[1].first, a[2].second - a[1].second};
	d[2] = {a[3].first - a[2].first, a[3].second - a[2].second};
	d[3] = {a[1].first - a[3].first, a[1].second - a[3].second};
	e[1] = {b[2].first - b[1].first, b[2].second - b[1].second};
	e[2] = {b[3].first - b[2].first, b[3].second - b[2].second};
	e[3] = {b[1].first - b[3].first, b[1].second - b[3].second};
	sort(d + 1, d + 3 + 1), sort(e + 1, e + 3 + 1);
	if(d[1] != e[1] || d[2] != e[2] || d[3] != e[3]){
		cout << "No\n";
		return;
	}
	if (!check()){
		cout << "No\n";
		return;
	}
	swap(a[1] , a[2]);
	swap(a[2] , a[3]);
	swap(b[1] , b[2]);
	swap(b[2] , b[3]);
	if (!check()){
		cout << "No\n";
		return;
	}
	swap(a[1] , a[2]);
	swap(a[2] , a[3]);
	swap(b[1] , b[2]);
	swap(b[2] , b[3]);
	if (!check()){
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
}
signed main(){
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin >> T;
	for(; T; --T) solve();
	return 0;
}