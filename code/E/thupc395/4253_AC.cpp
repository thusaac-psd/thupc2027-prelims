#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Begin;
const int inf = 0x3f3f3f3f3f3f3f3f, MAX_Memory = 256;
int n, bit[1000005];
int lowbit(int x){
	return (x & -x);
}
void update(int x, int val){ x += 5;
	for(int i = x; i <= 1000000; i += lowbit(i)){
		bit[i] += val;
	}
}
int query(int x){ x += 5;
	int res = 0;
	for(int i = x; i; i -= lowbit(i)){
		res += bit[i];
	}
	return res;
}
void Solve(int Case){
	cin >> n;
	if(n == 1){
		cout << "0" << endl;
		cout << "1" << endl;
		return;
	}
	if(n == 2){
		cout << "1" << endl;
		cout << "1 1" << endl;
		string s; cin >> s;
		if(s == "1") cout << "1" << endl;
		else cout << "2" << endl;
		return;
	}
	if(n == 3){
		cout << "2" << endl;
		cout << "1 1" << endl;
		cout << "2 2" << endl;
		string s; cin >> s;
		if(s == "10") cout << "1" << endl;
		else if(s == "01") cout << "2" << endl;
		else cout << "3" << endl;
		return;
	}
	if(n % 2 == 0){
		cout << n / 2 << endl;
		for(int i = 1; i <= n / 2; i ++){
			cout << i << " " << i + n / 2 - 1 << endl;
		}
		string s; cin >> s; s = " " + s;
		for(int i = 1; i <= n / 2; i ++){
			if(s[i] - '0' == 1) update(0, 1), update(i, -1), update(i + n / 2, 1);
			else update(i, 1), update(i + n / 2, -1);
		}
		for(int i = 1; i <= n; i ++){
			if(query(i) == 0){
				cout << i << endl;
				return;
			}
		}
	}
	else{
		cout << n / 2 + 1 << endl;
		for(int i = 1; i <= n / 2; i ++){
			cout << i << " " << i + n / 2 - 1 << endl;
		}
		cout << n << " " << n << endl;
		string s; cin >> s; s = " " + s;
		for(int i = 1; i <= n / 2; i ++){
			if(s[i] - '0' == 1) update(0, 1), update(i, -1), update(i + n / 2, 1);
			else update(i, 1), update(i + n / 2, -1);
		}
		if(s[n / 2 + 1] - '0' == 1) update(0, 1), update(n, -1);
		else update(n, 1);
		for(int i = 1; i <= n; i ++){
			if(query(i) == 0){
				cout << i << endl;
				return;
			}
		}
	}
}
bool End;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int t = 1;
	// cin >> t;
	for(int i = 1; i <= t; i ++){
		Solve(i);
	}
	cerr << "\nMemory Limit: " << abs(&End - &Begin) / 1048576 << "MB / " << MAX_Memory << "MB";
	if(abs(&End - &Begin) > MAX_Memory * 1048576) cerr << "\nMemory is Not Enough!"; return 0;
}