/*
 #pragma GCC optimize("unroll-loops")
 #pragma GCC optimize("unroll-all-loops")
 #pragma GCC optimize("O3")
 #pragma GCC optimize("Ofast")
 #pragma GCC optimize("fast-math")
 #pragma GCC optimize("no-stack-protector")
*/
#include<bits/stdc++.h>
#define int long long

#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define frr(i,a,b) for(int i=(a);i<(b);i++)

#define dpf push_front
#define pb push_back
#define is insert
#define ppb pop_back
#define ppf pop_front

#define prq priority_queue
#define gYES cout << "YES\n"
#define gNO cout << "NO\n"
#define gYes cout << "Yes\n"
#define gNo cout << "No\n"
#define fi first
#define se second
#define mpr make_pair
#define pii pair<int,int>
const int MOD=998244353;
const int Mod=1e9+7;
const int N=2e6;
using namespace std;
int max(int ax,int ay){ return (ax>ay)?ax:ay; }
int min(int ax,int ay){ return (ax<ay)?ax:ay; }
int abss(int ax){ return max(ax,-ax); }
int qpow(int x,int y,int mod=MOD){
	int a=1;
	while(y){
		if(y&1) a=a*x%mod;
		x=x*x%mod;
		y>>=1;
	}return a;
}
void fastIO(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0); }
int n,a[N+5],b[N+5];
/*
11100000
00011110
00111000
01111111
*/
void solve(){
	cin >> n;
	cout << n-1 << endl;
	fr(i,1,n-1){
		cout << i << ' ' << n << endl;
	}string s; cin >> s;
	s=' '+s;
	fr(i,1,n-1){
		if(s[i]=='0'){
			cout << i << endl;
			return;
		}
	}cout << n << endl;
}
signed main(){
	fastIO();
	int T=1;
	//cin >> T;
	while(T--){
		solve();
	}
	return 0;
}
