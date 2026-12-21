#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using i128 = long long;
template<typename T>
T chkmax(T a,T b){
	if(a < b){
		return b;
	}else{
		return a;
	}
}
template<typename T>
T chkmin(T a,T b){
	if(a < b){
		return a;
	}else{
		return b;
	}
}
template<typename T>
T gcd(T X,T Y){
	return Y ? gcd(Y,X % Y) : X;
}
template<typename T>
T Abs(T x){
	if(x > 0)return x;
	return -x;
}
template<typename T>
T ksm(T x,int y,T p){
	T ans = 1;
	while(y){
		if(y & 1)ans = 1ll * x * ans % p;
		x = 1ll * x * x % p;
		y >>= 1;
	}
	return (ans % p + p) % p;
}
#define int i64
bool flag = 1;
i128 check(i128 a1,i128 b1,i128 c1,i128 a2,i128 b2,i128 c2){
	if(a1 == 0 && b1 == 0){
		flag = 0;
		return 0;
	}
	if(a2 == 0 && b2 == 0){
		flag = 0;
		return 0;
	}
	i128 u = a2 * b1 - a1 * b2;
	i128 v = a2 * c1 - a1 * c2;
	if(u == 0){
		flag = 0;
		return 0;
	}else{
		if(v % u != 0){
			flag = 0;
			return 0;
		}else{
			i128 ans = v / u;
			if((a1 != 0 && (c1 - b1 * ans) % a1 != 0) || (a2 != 0 && (c2 - b2 * ans) % a2 != 0)){
				flag = 0;
				return 0;	
			}
			return v / u;
		}
	}
}
int x[4],y[4],u[4],v[4];
void solve(){
	for(int i = 1; i <= 3; i++)cin >> x[i] >> y[i];
	for(int i = 1; i <= 3; i++)cin >> u[i] >> v[i];
	for(int i = 1; i <= 3; i++){
		for(int j = 1; j <= 3; j++){
			for(int k = 1; k <= 3; k++){
				if(i == j || j == k || i == k)continue;
				if(u[k] - u[j] == 0)continue; 
				if((u[i] - u[j]) % (u[k] - u[j]) != 0)continue;
				i128 t = (u[i] - u[j]) / (u[k] - u[j]);
				if(v[k] - v[j] == 0)continue;
				if((v[i] - v[j]) % (v[k] - v[j]) != 0)continue;
				if((v[i] - v[j]) / (v[k] - v[j]) == t){
					cout << "NO" << '\n';
					return;
				}
			}
		}
	} 
	for(int i = 1; i <= 3; i++){
		for(int j = i + 1; j <= 3; j++){
			if((x[j] - x[i]) * (x[j] - x[i]) + (y[j] - y[i]) * (y[j] - y[i]) != (u[j] - u[i]) * (u[j] - u[i]) + (v[j] - v[i]) * (v[j] - v[i])){
				cout << "NO" << '\n';
				return;
			}
		}
	}
	i128 a = x[2] + x[3] - x[1],b = y[2] + y[3] - y[1];
	for(int i = 1; i <= 3; i++){
		flag = 1;
		i128 k = check(a - x[1],x[2] - x[1],u[i] - x[1],b - y[1],y[2] - y[1],v[i] - y[1]);
		if(flag == 0){
			cout << "NO" << '\n';
			return;
		}
		if((k % 3 + 3) % 3 != i - 1){
			cout << "NO" << '\n';
			return;
		}
	}
	cout << "YES" << '\n';
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T--)solve();
	return 0;
}