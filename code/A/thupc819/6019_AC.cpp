#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#define int long long
#define PII pair<int, int>
#define x first
#define y second
#define db(a) cout << (a) << endl
#define dbb(a,b) cout << (a) << ' ' << (b) << endl

using namespace std;

const int INF = 0x3f3f3f3f3f3f3f3fLL;
const int N = 28;

int s[N],s1[N];

void solve()
{
	string a,b;
	memset(s,0,sizeof s);
	memset(s1,0,sizeof s1);
	cin >> a >> b;
	for (int i = 0 ; i < a.size(); i ++ )
		s[a[i]-'a'] ++;
	for (int i = 0 ; i < b.size(); i ++ )
		s1[b[i]-'a'] ++;
	int flag = 0;
	for (int i = 0; i < 26; i ++ )
		flag |= (abs(s[i]-s1[i])%2 != 0);
	// cout << (abs((int)a.size()-(int)b.size()) % 2 != 0) << ' ';
	if (abs((int)a.size()-(int)b.size()) % 2 == 0 && !flag)
		cout << 1;
	else
		cout << 0;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;
    while (T--) solve();

    return 0;
}