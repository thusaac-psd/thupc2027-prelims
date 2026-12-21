#include <bits/stdc++.h>
#define int long long 
using namespace std;
const int N = 200005;
int n, c2, c3, a[N];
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
	for(int i = 0; i <= 100; i++) for(int j = 0; j <= 100; j++) f[i][j].clear(); 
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
	for(int i = 0; i <= c2; i++){
		for(int j = 0; j <= c3; j++){
			if(i == c2 && j == c3) break;
			if(f[i][j].size() % 2 && f[i][j].size() > 1) op(3, i, j);
			if(f[i][j].size() % 2) return cout << "No\n", void();
			while(f[i][j].size()) op(2, i, j);
		}
	}
	cout << "Yes\n";
	for(auto i: fs){ for(int j: i) cout << j << ' '; cout << '\n';}
}
signed main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0); 
	int T; cin >> T;
	while(T--) slv();
	return 0;
} 