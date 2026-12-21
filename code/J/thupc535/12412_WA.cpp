#include <bits/stdc++.h>
#define int long long 
using namespace std;
const int N = 500005;
int n, s[500005], l, r, rid;
vector <int> op;
void slv(int l, int r){
	while(r < n && s[r + 1] == s[r]) r++;
	while(l > 1 && s[l - 1] == s[l]) l--;
	cout << l << ' ' << r << '\n'; 
	if(r - l + 1 == 2){
		if(l == 1) return op.push_back(l), s[l] ^= 1, s[l + 1] ^= 1, slv(l, r + 1);
		return op.push_back(r), s[r] ^= 1, s[r - 1] ^= 1, slv(l - 1, r);
	}
	if(r - l + 1 == 3){
		if(n == 3 && s[l] == 0) return ; 
		op.push_back(l + 1);
		s[l] ^= 1, s[l + 1] ^= 1, s[l + 2] ^= 1;
		return slv(l, r);
	}
	if(r - l + 1 == n){
		if(s[l] == 1) for(int i = 1; i <= n; i += 3) op.push_back(i);
		return ;
	}
	if(s[l] == 1){
		op.push_back(l + 1), s[l] = s[l + 1] = s[l + 2] ^= 1;
		return slv(l, l + 2);
	}
	if(l <= n - r + 1 || r >= n){
		int t = max(l - 1, 1ll);
		while(t > 1 && s[t] == s[t - 1]) t--;
		if(l - t >= 3){
			op.push_back(l - 2), s[l - 3] = s[l - 2] = s[l - 1] ^= 1;
			return slv(l - 3, r); 
		} 
		if(t == 1 && r == n && l == 3) return op.push_back(1), void();
		if(t == 1 && r == n && l == 2) return op.push_back(3), op.push_back(2), void();
		if(l - t == 2){
			op.push_back(r - 1), s[l] = s[r - 1] = s[r] ^= 1;
			op.push_back(l - 1), s[l] = s[l - 1] = s[l - 2] ^= 1;
			return slv(l - 2, r - 2);
		}
		if(l - t == 1){
			if(r == n) op.push_back(l + 1), s[l] = s[l + 1] ^= 1; 
			else op.push_back(l + 1), s[l] = s[l + 1] = s[r] ^= 1;
			op.push_back(l), s[l - 1] = s[l] = s[l + 1] ^= 1;
			return slv(l - 1, r - 1);
		}
	}
	int t2 = min(r + 1, n);
	while(t2 < n && s[t2] == s[t2 + 1]) t2++;
	if(t2 - r >= 3){
		op.push_back(r + 2), s[r + 3] = s[r + 2] = s[r + 1] ^= 1;
		return slv(l, r + 3); 
	}
	if(t2 == n && l == 1 && r == n - 2) return op.push_back(n), void();
	if(t2 == n && l == 1 && r == n - 1) return op.push_back(n - 2), op.push_back(n - 1), void();
	if(t2 - r == 2){
		op.push_back(l + 1), s[l] = s[l + 1] = s[r] ^= 1;
		op.push_back(r + 1), s[r] = s[r + 1] = s[r + 2] ^= 1;
		return slv(l + 2, r + 2);
	}
	if(t2 - r == 1){
		if(l == 1) op.push_back(r - 1), s[r] = s[r - 1] ^= 1;
		else op.push_back(r - 1), s[r] = s[r - 1] = s[l] ^= 1;
		op.push_back(r), s[r - 1] = s[r] = s[r + 1] ^= 1;
		return slv(l + 1, r + 1);
	}
}
void calc(){
	cin >> n;
	char c;
	for(int i = 1; i <= n; i++) cin >> c, s[i] = c - '0';
	int fl = 0;
	for(int i = 1; i + 2 <= n; i++) if(s[i] == s[i + 1] && s[i + 1] == s[i + 2]){ slv(i, i + 2), fl = 1; break;} 
	if(s[1] == s[2] && !fl) slv(1, 2), fl = 1;
	if(s[n] == s[n - 1] && !fl) slv(n - 1, n), fl = 1;
	if(!fl) return cout << "-1\n", void();
	reverse(op.begin(), op.end());
	cout << op.size() << '\n';
	for(int i: op) cout << i << ' '; cout << '\n';
//	for(int i = 1; i <= n; i++) s[i] = 0;
//	for(int i: op){
//		int t1 = i - 1, t2 = i + 1;
//		while(t1 && s[t1] != s[i]) t1--;
//		while(t2 <= n && s[t2] != s[i]) t2++;
//		s[i] ^= 1;
//		if(t1) s[t1] ^= 1;
//		if(t2) s[t2] ^= 1;
//	}
//	for(int i = 1; i <= n; i++) cout << s[i]; cout << '\n';
}
//001
//1011100011
signed main(){
	int T; cin >> T;
	while(T--) calc();
	return 0;
}
//1010101010101010101010101010101010101010101010101010101010101010101010101010101011
//110000011
//111001111
//000000001
//0000011
