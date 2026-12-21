#include <bits/stdc++.h>

using namespace std;

int T;
pair < int , int > a[5] , b[5] , c[5] , d[5] , e[5];

int main () {
	ios_base::sync_with_stdio(0);
	cin.tie(nullptr);
	cin >> T;
	while (T --) {
		for (int i = 1; i <= 3; i ++)
			cin >> a[i].first >> a[i].second;
		for (int i = 1; i <= 3; i ++)
			cin >> e[i].first >> e[i].second;
		memcpy(b , a , sizeof b);
		memcpy(c , a , sizeof c);
		memcpy(d , a , sizeof d);
		b[1].first = b[2].first + b[3].first - b[1].first;
		b[1].second = b[2].second + b[3].second - b[1].second;
		c[2].first = c[1].first + c[3].first - c[2].first;
		c[2].second = c[1].second + c[3].second - c[2].second;
		d[3].first = d[2].first + d[1].first - d[3].first;
		d[3].second = d[2].second + d[1].second - d[3].second;
		bool ans = 1;
		for (int i = 1; i <= 3; i ++)
			ans &= (e[i].first == b[i].first && e[i].second == b[i].second);
		if (ans) {
			cout << "Yes\n";
			continue;
		}
		ans = 1;
		for (int i = 1; i <= 3; i ++)
			ans &= (e[i].first == c[i].first && e[i].second == c[i].second);
		if (ans) {
			cout << "Yes\n";
			continue;
		}
		ans = 1;
		for (int i = 1; i <= 3; i ++)
			ans &= (e[i].first == d[i].first && e[i].second == d[i].second);
		if (ans) {
			cout << "Yes\n";
			continue;
		}
		
		bool fl = 1;
		int tx = e[1].first - a[1].first , ty = e[1].second - a[1].second;
		for (int i = 2; i <= 3; i ++)
			fl &= (e[i].first - a[i].first == tx && e[i].second - a[i].second == ty);
			
		tx = max(abs(a[1].first - a[2].first) , 1) , ty = max(abs(a[1].second - a[2].second) , 1);
		bool f1 = 1;
		for (int i = 1; i <= 3; i ++)
			f1 &= ((abs(e[i].first - a[i].first) % tx == 0) && (abs(e[i].second - a[i].second) % ty == 0));
			
		tx = max(abs(a[1].first - a[3].first) , 1) , ty = max(abs(a[1].second - a[3].second) , 1);
		bool f2 = 1;
		for (int i = 1; i <= 3; i ++)
			f2 &= ((abs(e[i].first - a[i].first) % tx == 0) && (abs(e[i].second - a[i].second) % ty == 0));
			
		tx = max(abs(a[2].first - a[3].first) , 1) , ty = max(abs(a[2].second - a[3].second) , 1);
		bool f3 = 1;
		for (int i = 1; i <= 3; i ++)
			f3 &= ((abs(e[i].first - a[i].first) % tx == 0) && (abs(e[i].second - a[i].second) % ty == 0));
		
		fl &= (f1 | f2 | f3);
		
		int ttx = (e[1].first - a[1].first) / tx + 1 , tty = (e[1].second - a[1].second) / ty + 1;
		if ((ttx * 2 + tty * 2 - 3) % 4 != 1 && (ttx * 2 + tty * 2 - 3) % 4 != 3)
			fl = 0;
		
		if (fl) {
			cout << "Yes\n";
			continue;
		}
		fl = 1;
		tx = e[1].first - b[1].first , ty = e[1].second - b[1].second;
		for (int i = 2; i <= 3; i ++)
			fl &= (e[i].first - b[i].first == tx && e[i].second - b[i].second == ty);
		tx = max(abs(b[1].first - b[2].first) , 1) , ty = max(abs(b[1].second - b[2].second) , 1);
		f1 = 1;
		for (int i = 1; i <= 3; i ++)
			f1 &= ((e[i].first - b[i].first) % tx == 0 && (e[i].second - b[i].second) % ty == 0);
		tx = max(abs(b[1].first - b[3].first) , 1) , ty = max(abs(b[1].second - b[3].second) , 1);
		f2 = 1;
		for (int i = 1; i <= 3; i ++)
			f2 &= ((e[i].first - b[i].first) % tx == 0 && (e[i].second - b[i].second) % ty == 0);
		tx = max(abs(b[2].first - b[3].first) , 1) , ty = max(abs(b[2].second - b[3].second) , 1);
		f3 = 1;
		for (int i = 1; i <= 3; i ++)
			f3 &= ((e[i].first - b[i].first) % tx == 0 && (e[i].second - b[i].second) % ty == 0);
		fl &= (f1 | f2 | f3);
		ttx = (e[1].first - b[1].first) / tx + 1 , tty = (e[1].second - b[1].second) / ty + 1;
		if ((ttx * 2 + tty * 2 - 3) % 4 != 1 && (ttx * 2 + tty * 2 - 3) % 4 != 3)
			fl = 0;
		if (fl) {
			cout << "Yes\n";
			continue;
		}
		cout << "No\n";
	}
	return 0;
}