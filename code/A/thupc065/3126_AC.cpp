#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define debug(x) cout << #x << " = " << x << "\n";
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define ull unsigned long long
#define vall(v) v.begin(), v.end()
#define vsz(v) (int)v.size()
#define ll long long

bool MemoryST;

const int N=1e6+10;

string s,t;
int ch[N];

void Mainsolve() {
	cin>>s>>t;
	rep(p,0,25) ch[p]=0;
	rep(i,0,vsz(s)-1) {
		ch[s[i]-'a']++;
	}
	rep(i,0,vsz(t)-1) {
		ch[t[i]-'a']++;
	}
	rep(p,0,25) if(ch[p]&1) {
		cout<<"0"; return ;
	}
	cout<<"1";
}

bool MemoryED;
int main() {
//	freopen (".in", "r", stdin);
//	freopen (".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

	cerr << fixed << setprecision(6) << (&MemoryST - &MemoryED) / 1024.0 / 1024.0 << "MB\n";

	int T = 1; cin >> T;
	while (T--) Mainsolve();

	cerr << endl << 1e3 * clock() / CLOCKS_PER_SEC << "ms\n";
	return 0;
}