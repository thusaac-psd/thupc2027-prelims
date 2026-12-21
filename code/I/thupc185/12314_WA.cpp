#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
void solve(){
	ll x, y, x2, y2, x3, y3;
	cin >> x >> y >> x2 >> y2 >> x3 >> y3;
	ll a, b, c, d, e, f;
	cin >> a >> b >> c >> d >> e >> f;
	a += x;
	b += y;
	c += x2;
	d += y2;
	e += x3;
	f += y3;
	if(a == 2 * x && b == 2 * y && c == 2 * x2 && d == 2 * y2 && e == 2 * x3 && f == 2 * x3){
		cout << "Yes" << endl;
		return ;
	}
	ll dx = (a & 1) + (c & 1) + (e & 1), dy = (b&1) + (d&1) + (f&1);
	if(dx == 3 || dy == 3){
		cout << "No" << endl;
	}else{
		cout << "Yes" << endl;
	}
}
int main(){
	ll T = 1;
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
} 