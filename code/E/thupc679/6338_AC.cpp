#include <bits/stdc++.h>
using namespace std;

#define int long long
#define PII pair<int, int>
#define fi first
#define se second
#define pb push_back
#define endl '\n'

const int MOD = 1e9 + 7;
const int INF = 0x3f3f3f3f3f3f3f3f;
const int MAXN = 1e5 + 7;

inline int read()
{
	int x = 0, w = 1;
	char ch = getchar();
	while(ch > '9' || ch < '0')
	{
		if(ch == '-')
		{
			w = -1;
		}
		ch = getchar();
	}
	while(ch <= '9' && ch >= '0')
	{
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * w;
}

inline void write(int x)
{
	if(x < 0)
	{
		putchar('-');
		x = -x;
	}
	if(x > 9)
	{
		write(x / 10);
	}
	putchar(x % 10 + '0');
}

#ifdef LOCAL
#define debug(x) cerr << #x << " = " << x << endl
#else
#define debug(x)
#endif

signed main()
{
	#ifdef LOCAL
	//freopen("test.in", "r", stdin);
	//freopen("test.out", "w", stdout);
	#endif

//	ios::sync_with_stdio(false);
//	cin.tie(nullptr);
	
	int n = read();
	cout<<(n + 1) / 2<<endl;
	
	int m = (n + 1) / 2;
	for(int i = 1;  i <= m;  i++)
	{
		cout<<i<<' '<<i + m - 1<<endl;
	}
	cout.flush();
	
	string pt;
	cin>>pt;
	
	int pos = 0;
	{
		if(pt[0] == '1')
		{
			int cnt = 0;
			while(cnt < m && pt[cnt] == '1')
			{
				cnt++;
			}
			pos = cnt;
		}
		else
		{
			int cnt = 0;
			while(cnt < m && pt[m - cnt - 1] == '1')
			{
				cnt++;
			}
			pos = 2 * m - cnt;
		}
	}
	
	cout<<pos<<endl;
	cout.flush();
	
	return 0;
}