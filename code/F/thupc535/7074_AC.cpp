#include <bits/stdc++.h>
#define int long long 
using namespace std;
const int N = 200005;
int n, c2, c3, a[N], c[105];
vector <int> f[105][105];
vector <vector <int> > fs; 
void op(int tp, int w1, int w2){
	int b[5], c = 0;
	while(c < tp) b[++c] = f[w1][w2].back(), f[w1][w2].pop_back();
	sort(b + 1, b + c + 1); 
	vector <int> h = {c};
	for(int i = 1; i <= c; i++) h.push_back(b[i]);
	fs.push_back(h);
	if(c == 2) f[w1 + 1][w2].push_back(b[1]);
	else f[w1][w2 + 1].push_back(b[1]);
}
void slv(){
	fs.clear();
	cin >> n;
	int sum = 0; 
	c2 = c3 = 0;
	for(int i = 0; i <= 70; i++) for(int j = 0; j <= 50; j++) f[i][j].clear(), c[j] = 0;
	for(int i = 1; i <= n; i++) cin >> a[i], sum += a[i]; 
	while(sum % 2 == 0) c2++, sum /= 2;
	while(sum % 3 == 0) c3++, sum /= 3;
	for(int i = 1; i <= n; i++){
		if(a[i] % sum) return cout << "No\n", void();
		a[i] /= sum;
		int w2 = 0, w3 = 0;
		while(a[i] % 2 == 0) w2++, a[i] /= 2;
		while(a[i] % 3 == 0) w3++, a[i] /= 3;
		if(w2 > c2 || w3 > c3) return cout << "No\n", void();
		f[w2][w3].push_back(i);
	}
	c[c3] = 1;
	vector <array <int, 3> > pr;
	for(int i = c2; ~i; i--){
		vector <array <int, 3> > tp;
		int fl = 0;
		for(int j = 0; j <= c3; j++){
			c[j] -= f[i][j].size();
			while(c[j] < 0) tp.push_back({3, i, j}), c[j] += 3, c[j + 1]--;
			if(i == 0 && c[j]) fl = 1;
		}
		if(c[c3 + 1] < 0 || fl) return cout << "No\n", void();
		reverse(tp.begin(), tp.end());
		for(auto i: tp) pr.push_back(i);
		for(int j = 0; j <= c3; j++){
			for(int k = 0; k < c[j]; k++) pr.push_back({2, i - 1, j});
			c[j] *= 2;
		}
	}
	reverse(pr.begin(), pr.end());
	cout << "Yes\n";
	for(auto i: pr) op(i[0], i[1], i[2]);
	cout << fs.size() << '\n'; 
	for(auto i: fs){ for(int j: i) cout << j << ' '; cout << '\n';}
}
signed main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0); 
	int T; cin >> T;
	while(T--) slv();
	return 0;
}
