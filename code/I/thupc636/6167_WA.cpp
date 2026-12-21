# include <bits/stdc++.h>
# define int long long
using namespace std;
struct Dir
{
	int x, y;
}p[4], q[4];
inline Dir operator - (Dir a, Dir b)
{
	return {a.x - b.x, a.y - b.y};
}
inline Dir operator + (Dir a, Dir b)
{
	return {a.x + b.x, a.y + b.y};
}
inline Dir operator * (int a, Dir b)
{
	return {a * b.x, a * b.y};
}
inline int check (Dir f)
{
	int a = p[2].x, b = p[2].y, c = p[3].x, d = p[3].y;
	int mod = (a * d - b * c);
	int i, j;
	int n = f.x, m = f.y;
	if((n * d - m * c) % mod != 0) return -1;
	if((a * m - b * n) % mod != 0) return -1;
	i = (n * d - m * c) / mod, j = (a * m - b * n) / mod;
	int k = ((i - j) % 3 + 3) % 3;
	return k + 1;
}
void solve()
{
	for(int i = 1; i <= 3; i++) cin >> p[i].x >> p[i].y;
	for(int i = 1; i <= 3; i++) cin >> q[i].x >> q[i].y;
	q[1] = q[1] - p[1];
	q[2] = q[2] - p[1];
	q[3] = q[3] - p[1];
	p[2] = p[2] - p[1];
	p[3] = p[3] - p[1];
	for(int i = 1; i <= 3; i++) 
		if(check(q[i]) != i)
		{
			cout << "No\n";
			return;
		}
	cout << "Yes\n";
}
signed main()
{
	int T;
	cin >> T;
	while(T--) solve();
}