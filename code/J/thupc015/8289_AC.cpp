#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 5;

int n;
char s[N];

void flip(char &c)
{
	c = (c == '0' ? '1' : '0');
}

vector<int> ans;

void solve(int l, int r)
{
	// cout << l << ' ' << r << '\n';
	// for(int i = 1; i<= n; i++ )cout << s[i]; cout << '\n';
	if(l == 1 && r == n) return;
	if(l > 1 && s[l - 1] == '0') {solve(l - 1, r); return;}
	if(r < n && s[r + 1] == '0') {solve(l, r + 1); return;}
	
	if(r <= n - 3 && s[r + 1] == s[r + 2] && s[r + 2] == s[r + 3])
	{
		ans.push_back(r + 2);
		flip(s[r + 1]), flip(s[r + 2]), flip(s[r + 3]);
		solve(l, r + 3); return;
	}
	
	if(r == n - 2 && s[r + 1] == s[r + 2])
	{
		ans.push_back(r + 2);
		flip(s[r + 1]), flip(s[r + 2]);
		solve(l, r + 2); return;
	}
	
	if(l >= 4 && s[l - 1] == s[l - 2] && s[l - 2] == s[l - 3])
	{
		ans.push_back(l - 2);
		flip(s[l - 1]), flip(s[l - 2]), flip(s[l - 3]);
		solve(l - 3, r); return;
	}
	
	if(l == 3 && s[l - 1] == s[l - 2])
	{
		ans.push_back(l - 2);
		flip(s[l - 2]), flip(s[l - 1]);
		solve(l - 2, r); return;
	}
	
	if(l >= 3 && s[l - 1] == '1')
	{
		if(l >= 4 && s[l - 2] == '1')
		{
			if(r == n)
			{
				// cout << r << '.';
				ans.push_back(r);
				flip(s[l]), flip(s[r]);
				solve(l + 1, r - 1);
			}
			else
			{
				ans.push_back(r - 1);
				flip(s[l]), flip(s[r - 1]), flip(s[r]);
				solve(l + 1, r - 2);
			}
			return;
		}
		else
		{
			if(r == n)
			{
				ans.push_back(l + 1);
				flip(s[l]), flip(s[l + 1]);
				solve(l + 2, r);
			}
			else
			{
				ans.push_back(l + 1);
				flip(s[l]), flip(s[l + 1]), flip(s[r]);
				solve(l + 2, r - 1);
			}
		}
		return;
	}
	
	if(r <= n - 2 && s[r + 1] == '1')
	{
		if(r <= n - 3 && s[r + 2] == '1')
		{
			if(l == 1)
			{
				ans.push_back(l);
				flip(s[l]), flip(s[r]);
				solve(l + 1, r - 1);
			}
			else
			{
				ans.push_back(l + 1);
				flip(s[l]), flip(s[l + 1]), flip(s[r]);
				solve(l + 2, r - 1);
			}
		}
		else
		{
			if(l == 1)
			{
				ans.push_back(r - 1);
				flip(s[r - 1]), flip(s[r]);
				solve(l, r - 2);
			}
			else
			{
				ans.push_back(r - 1);
				flip(s[l]), flip(s[r - 1]), flip(s[r]);
				solve(l + 1, r - 2);
			}
		}
		return;
	}
	if(l == 2 && s[l - 1] == '1' && r == n - 1 && s[r + 1] == '1')
	{
		ans.push_back(n - 2);
		flip(s[2]), flip(s[n - 2]), flip(s[n - 1]);
		solve(3, n - 3);
		return;
	}
	
	if(l == 2 && s[l - 1] == '1')
	{
		ans.push_back(3);
		flip(s[2]), flip(s[3]);
		
		ans.push_back(2);
		flip(s[1]), flip(s[2]), flip(s[3]);
		solve(1, r);
		return;
	}
	
	if(r == n - 1 && s[r + 1] == '1')
	{
		ans.push_back(n - 2);
		flip(s[n - 2]), flip(s[n - 1]);
		
		ans.push_back(n - 1);
		flip(s[n - 2]), flip(s[n - 1]), flip(s[n]);
		solve(l, n);
		return;
	}
	
	
	exit(1);
	return;
}

void solve()
{
	cin >> n;
	bool flag0 = 1, flag1 = 1;
	for(int i = 1; i <= n; i++)
		cin >> s[i], flag0 &= (s[i] == '0'), flag1 &= (s[i] == '1');
	// 特判全 0/1
	
	// cout << n << ' ';
	// for(int i = 1; i <= n; i++) cout <<s[i]; cout << ' ';
	
	if(flag0 == 1)
	{
		cout << "0\n\n";
		return;
	}
	else
	{
		ans.clear();
		bool flag = 0;
		int ts = 0;
		if(s[1] == s[2] || s[n] == s[n - 1]) flag = 1;
		for(int i = 1; i + 3 - 1 <= n; i++)
		{
			if(s[i] == s[i + 1] && s[i + 1] == s[i + 2] && s[i] == '1')
			{
				ans.push_back(i + 1);
				flip(s[i]), flip(s[i + 1]), flip(s[i + 2]);
			}
		}
		for(int i = 1; i + 3 - 1 <= n; i++)
			if(s[i] == s[i + 1] && s[i + 1] == s[i + 2]) flag = 1, ts = i;
		// if(s[1] == s[2])
		if(!flag)
		{
			cout << "-1\n";
			return;
		}
		
		// vector<int> ans;
		
		if(ts)
		{
			// cout << ts << '.';
			solve(ts, ts + 2);
			// cout << "-2\n";
		}
		else if(s[1] == s[2])
		{
			if(s[1] == '1')
			{
				ans.push_back(1);
				flip(s[1]), flip(s[2]);
			}
			solve(1, 2);
		}
		else if(s[n] == s[n - 1])
		{
			if(s[n] == '1')
			{
				ans.push_back(n);
				flip(s[n - 1]), flip(s[n]);
			}
			solve(n - 1, n);
		}
		cout << ans.size() << '\n';
		reverse(ans.begin(), ans.end());
		for(auto p : ans) cout << p << ' ';
		cout << '\n';
	}
	return;
}

int main()
{
	ios :: sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int t; cin >> t;
	while(t--) solve();
	return 0;
}