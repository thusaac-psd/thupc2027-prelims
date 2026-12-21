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

bool now1[107], now2[107];

signed main()
{
	#ifdef LOCAL
	//freopen("test.in", "r", stdin);
	//freopen("test.out", "w", stdout);
	#endif

	int t = read();
	
	while(t--)
	{
		string a, b;
		cin>>a>>b;
		memset(now1, 0, sizeof(now1));
		memset(now2, 0, sizeof(now2));
		for(char c : a)
		{
			now1[c - 'a'] ^= 1;
		}
		for(char c : b)
		{
			now2[c - 'a'] ^= 1;
		}
		int f = 1;
		for(int i = 0;  i < 26;  i++)
		{
			if(now1[i] != now2[i])
			{
				f = 0;
				break;
			}
		}
		if(f)
		{
			cout<<1;
		}
		else
		{
			cout<<0;
		}
	}
	
	return 0;
}
