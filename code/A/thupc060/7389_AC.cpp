#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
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
#define N 2000005
string a,b;
int cnta[27],cntb[27];
void solve(){
	for(int i = 1; i <= 26; i++)cnta[i] = cntb[i] = 0;
	cin >> a >> b;
	for(int i = 0; i < a.size(); i++){
		++cnta[a[i] - 'a' + 1];
		if(cnta[a[i] - 'a' + 1] >= 2)cnta[a[i] - 'a' + 1] -= 2;
	}
	for(int i = 0; i < b.size(); i++){
		++cntb[b[i] - 'a' + 1];
		if(cntb[b[i] - 'a' + 1] >= 2)cntb[b[i] - 'a' + 1] -= 2;
	}
	for(int i = 1; i <= 26; i++){
		if(cnta[i] != cntb[i]){
			cout << 0;
			return;
		}
	}
	cout << 1;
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
