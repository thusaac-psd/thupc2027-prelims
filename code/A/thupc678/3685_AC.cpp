#include<bits/stdc++.h>
using namespace std;
const int N = 5e5+5;
#define ll long long
#define ull unsigned long long
#define ui unsigned int
typedef pair<int, int> pii;
typedef pair<ll, int> pli;
typedef pair<ll, ll> pll;
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
#define lid (id << 1)
#define rid (id << 1 | 1)
namespace Pinball{
	string s, t;
	int a[26], b[26];
	void Purgatory(){
		cin >> s >> t;
		memset(a, 0, sizeof a);
		memset(b, 0, sizeof b);
		for (char i : s) ++a[i - 'a'];
		for (char i : t) ++b[i - 'a'];
		for (int i = 0;i < 26;i++){
			if ((a[i] & 1) != (b[i] & 1)){
				cout << "0";
				return;
			}
		}
		cout << "1";
	}
}
signed main(){
	cin.tie(0)->sync_with_stdio(false);
	int T = 1, c;
	cin >> T;
	while (T--) Pinball::Purgatory();
	return 0; 
}