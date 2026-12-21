#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define FL(a,b,c) for(int a=(b),a##end=(c);a<=a##end;++a)
#define FR(a,b,c) for(int a=(b),a##end=(c);a>=a##end;--a)
#define lowbit(x) ((x)&-(x))
#define eb emplace_back
#define sz(x) (int)((x).size())
#define ALL(x) (x).begin(),(x).end()
#define int long long
#define vt vector
#define fr first
#define se second
// bool IOS=(cin.tie(0)->sync_with_stdio(0),0);
// #define LOCAL 
#ifdef LOCAL
bool IOS1=(freopen(LOCAL".in", "r", stdin),1);
bool IOS2=(freopen(LOCAL".out", "w", stdout),1);
#endif
#define mmt(x, y) memset(x, y, sizeof(x))
#define PII pair<int, int>
template<class T,class U>bool cmax(T&a,const U&b){return a<b?(a=b,1):0;}
template<class T,class U>bool cmin(T&a,const U&b){return a>b?(a=b,1):0;}
constexpr int N = 1e6 + 10;
int n;char x;
int32_t main(){
	cin >> n;
	int f = (n + 1) / 2;
	cout << f << endl;
	FL(i, 1, f)cout << i << " " << i + f - 1 << endl;
	fflush(stdout);
	string z;
	cin >> z;
	FL(i, 1, f - 1)if(z[i] != z[i - 1]){
		if(z[i - 1] == '1')cout << i;
		else cout << i + f;
		return 0;
	}
	if(z.back() == '1')cout << f;
	else cout << n << endl;
	return 0;
}