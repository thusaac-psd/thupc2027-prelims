#include <bits/stdc++.h>
#define N 150010
#define M 15000010
using namespace std;
int n, m, rot = 1, cnt;
int l[N], r[N], nw;
char s[M], c[M];
int ans;
int hd[M], nxt[M], dep[M], top[M];
int pos[N];
bitset<M> ed, vis;
inline int gt(int u, char c)
{
	for (int v = hd[u]; v; v = nxt[v])
		if (::c[v] == c)
			return v;
	return 0;
}
int q[M];
int b[M];
inline void ins(int u, int val)
{
	while (u != 1 && top[u] > 0)
	{
		int v = top[u], w = min(val, dep[u]);
		top[u] = ~b[w], b[w] = u, u = v;
	}
}
inline void sol()
{
	cnt = 1, hd[1] = 0, ed.reset(), vis.reset();
	for (int i = 1; i <= n; i++)
	{
		nw = 1;
		for (int j = l[i], v; j <= r[i]; j++, nw = v)
			if (!(v = gt(nw, s[j])))
				v = ++cnt, c[v] = s[j], hd[v] = 0, nxt[v] = hd[nw], hd[nw] = v, dep[v] = dep[nw] + 1;
		pos[i] = nw, ed[nw] = 1;
	}
	int h = 1, t = 0;
	for (int v = hd[1]; v; v = nxt[v]) top[v] = 1, q[++t] = v;
	while (h <= t)
	{
		int u = q[h++], w;
		for (int v = hd[u]; v; v = nxt[v])
		{
			nw = top[u];
			while (nw != 1 && !(w = gt(nw, c[v]))) nw = top[nw];
			if (nw == 1) w = gt(nw, c[v]);
			top[v] = w ? w : 1, q[++t] = v;
		}
	}
	int len = dep[pos[rot]]; ans = min(ans, len);
	for (int i = 1; i <= len; i++) b[i] = 0;
	ins(pos[rot], len);
	for (int i = len; i; i--)
		while (b[i])
		{
			int u = b[i], t = 0;
			b[i] = ~top[u];
			if (vis[u]) continue;
			q[++t] = u;
			while (t)
			{
				u = q[t--], vis[u] = 1;
				if (ed[u]) ans = min(ans, i), ins(u, i);
				for (int v = hd[u]; v; v = nxt[v]) if (!vis[v]) q[++t] = v;
			}
		}
	for (int i = 1; i <= n; i++) if (!vis[pos[i]]) ans = 0;
}
int main()
{
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	ans = 1e9;
	cin >> n;
	for (int i = 1; i <= n; i++) l[i] = m + 1, cin >> s + l[i], r[i] = (m += strlen(s + l[i])), rot = r[i] - l[i] < r[rot] - l[rot] ? i : rot;
	sol();
	if (ans == 0) return puts("0"), 0;
	for (int i = 1; i <= n; i++) reverse(s + l[i], s + r[i] + 1);
	sol();
	cout << ans;
	return 0;
}