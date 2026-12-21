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
#define N 100005
int n,m;
int l[N],r[N];
void build(int pl,int pr){
	if(pr - pl + 1 <= 2)return;
	int mid = (pl + pr) >> 1;
	int midl = (pl + mid) >> 1;
	int midr = (pr + mid + 1) >> 1;
	l[++m] = midl + 1;
	r[m] = midr;
	build(pl,mid);
	build(mid + 1,pr);
}
int cnt[N];
void solve(){
	cin >> n;
	m = 0;
	memset(cnt,0,sizeof(cnt));
	++m;
	l[1] = 1;
	r[1] = n / 2;
	build(1,n);
	cout << m << endl;
	for(int i = 1; i <= m; i++)cout << l[i] << ' ' << r[i] << endl;
	for(int i = 1; i <= m; i++){
		char c;
		cin >> c;
		if(c == '0'){
			++cnt[1];
			--cnt[l[i]];
			++cnt[r[i] + 1];
			--cnt[n + 1];
		}else{
			++cnt[l[i]];
			--cnt[r[i] + 1];
		}
	}
	for(int i = 1; i <= n; i++){
		cnt[i] += cnt[i - 1];
		if(cnt[i] == m){
			cout << i << endl;
			return;
		}
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T = 1;
	while(T--)solve();
	return 0;
}
