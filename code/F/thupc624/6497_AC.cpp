#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2e5 + 5 , M = 65;
int n , a[N] , b[M][M] , p , q , c[M];
vector <pair <pair <int , int> , char> > ans;
vector <int> vec[M][M]; 
pair <pair <int , int> , bool> fun(int x){
	int cnt2 = 0 , cnt3 = 0;
	while (x % 2 == 0) x /= 2 , ++cnt2;
	while (x % 3 == 0) x /= 3 , ++cnt3;
	return {{cnt2 , cnt3} , (x != 1)};
}
bool solve(){
	ans.clear();
	memset(b , 0 , sizeof b);
	memset(c , 0 , sizeof c);
	for (int i = 0;i <= 60;i++){
		for (int j = 0;j <= 60;j++) vec[i][j].clear();
	} 
	cin >> n;
	int x = 0;
	for (int i = 1;i <= n;i++){
		cin >> a[i];
		x = __gcd(x , a[i]);
	}
	for (int i = 1;i <= n;i++) a[i] /= x;
	int sum = 0;
	for (int i = 1;i <= n;i++) sum += a[i];
	pair <pair <int , int> , bool> it = fun(sum);
	p = it.first.first , q = it.first.second;
	if (it.second) return 0;
	for (int i = 1;i <= n;i++){
		it = fun(a[i]);
		if (it.second) return 0;
		vec[it.first.first][it.first.second].push_back(i); 
		++b[it.first.first][it.first.second];
	}
	for (int i = 0;i <= 60;i++){
		for (int j = 0;j <= 60;j++){
			if (b[i][j] && i > p && j > q) return 0;
		}
	}
	c[p] = 1;
//	for (int i = 0;i <= p;i++){
//		for (int j = 0;j <= q;j++) cout << b[i][j];
//		cout << '\n';
//	}
	for (int j = q;j >= 0;j--){
//		for (int i = 0;i <= p;i++) cout << c[i];
//		cout << '\n';
		for (int i = 0;i <= p;i++){
			if (c[i] > n) return 0;
		}
		for (int i = 0;i <= p;i++) c[i] -= b[i][j];
		c[p + 1] = n;
//		for (int i = 0;i <= p;i++) cout << c[i];
//		cout << '\n';
		for (int i = 0;i <= p;i++){
			while (c[i] < 0){
				ans.push_back({{i , j} , 'i'});
				c[i] += 2;
				c[i + 1] -= 1;
			}
		}
		if (c[p + 1] != n) return 0;
		if (!j) continue;
		for (int i = 0;i <= p;i++){
			for (int t = 1;t <= c[i];t++) ans.push_back({{i , j - 1} , 'j'});
			c[i] *= 3;
		}
	}
	return 1;
}
void merge(int x , int y , char z){
	if (z == 'i'){
		int p = vec[x][y].back();
		vec[x][y].pop_back(); 
		int q = vec[x][y].back();
		vec[x][y].pop_back();
		cout << "2 " << p << ' ' << q << '\n';
		vec[x + 1][y].push_back(min(p , q)); 
	} 
	else{
		int p = vec[x][y].back();
		vec[x][y].pop_back(); 
		int q = vec[x][y].back();
		vec[x][y].pop_back();
		int r = vec[x][y].back();
		vec[x][y].pop_back();
		cout << "3 " << p << ' ' << q << ' ' << r << '\n';
		vec[x][y + 1].push_back(min(p , min(q , r))); 
	} 
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int cases;
	cin >> cases;
	while (cases--){
		if (solve()){
			cout << "Yes\n";
			cout << ans.size() << '\n'; 
			sort(ans.begin() , ans.end());
			for (pair <pair <int , int> , char> i : ans){
				merge(i.first.first , i.first.second , i.second);
			}
		}
		else cout << "No\n";
	}
	return 0;
}
