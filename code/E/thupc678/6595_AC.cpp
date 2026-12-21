#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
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
	int n, m;
	int a[N], b[N];
	int cnt[N];
	void Purgatory(){
		cin >> n;
		if (n == 2){
			cout << "1\n2 2\n";
			fflush(stdout);
			int x;
			cin >> x;
			cout << x + 1 << endl;
			return;
		}
		m = (n + 1) / 2;
		cout << m << '\n';
		for (int i = 0;i < m;i++){
			a[i] = 2 * i + 1;
			b[i] = a[i] + 2;
			a[i] = max(2, a[i]);
			b[i] = min(n, b[i]);
			cout << a[i] << ' ' << b[i] << '\n';
		}
		fflush(stdout);
		string s;
		cin >> s;
		int x = 0;
		for (char i : s) x += (i == '1');
		if (!x){
			cout << 1 << endl;
			return;
		}
		for (int i = 0;i < m;i++){
			if (x == 1 && s[i] == '1'){
				if (!i) cout << 2;
				else cout << a[i] + 1;
				break;
			}
			else if (x == 2 && s[i] == '1'){
				cout << b[i];
				break;
			}
		}
		cout << endl;
	}
}
/*
m>=ceil(log_2 n)

n=4:
0110
0011

n=6:
000011
001110
011000

n=8:
01100000
00111000
00001110
00000011

1: 0
2: 1
3: 2
4: 2
5: 3
6: 3
7: ?
8: 4
*/
signed main(){
	// cin.tie(0)->sync_with_stdio(false);
	int T = 1, c;
	while (T--) Pinball::Purgatory();
	return 0; 
}