#include <bits/stdc++.h>
#define N 150010
#define M 15000010
using namespace std;
int n, m, rot = 1, cnt, l[N], r[N], pos[N];
char s[M], c[M];
int hd[M], nxt[M], top[M], dep[M], q[M], fa[M];
int tr[19000][26], ct, qe[N];
bitset<M> ed, vis;
int b[M], ans;
inline int gt(int u, char x)
{
	if (q[u] > 0) return tr[q[u]][x - 'a'];
	if (!(q[u] & (1 << (x - 'a')))) return 0;
	for (int v = hd[u]; v; v = nxt[v]) if (c[v] == x) return v;
	return 0;
}
inline void build()
{
	cnt = 1, q[1] = ++ct, hd[1] = 0, ed.reset(), vis.reset();
	for (int i = 1; i <= n; i++)
	{
		int u = 1;
		for (int j = l[i], v; j <= r[i]; j++, u = v)
			if (!(v = gt(u, s[j])))
			{
				v = ++cnt, fa[v] = u, c[v] = s[j], dep[v] = dep[u] + 1;
				if (q[u] > 0) tr[q[u]][c[v] - 'a'] = v;
				else q[u] |= 1 << (c[v] - 'a');
				q[v] = dep[v] <= 3 ? ++ct : INT_MIN;
				nxt[v] = hd[u], hd[u] = v;
			}
		pos[i] = u, ed[u] = 1;
	}
	int h = 0, t = 0;
	for (int v = hd[1]; v; v = nxt[v]) top[v] = 1, qe[t++ % N] = v;
	while (h < t)
	{
		int u = qe[h++ % N];
		for (int v = hd[u]; v; v = nxt[v])
		{
			int nw = top[u], w;
			while (nw != 1 && !(w = gt(nw, c[v]))) nw = top[nw];
			if (nw == 1) w = gt(nw, c[v]);
			top[v] = w ? w : 1, qe[t++ % N] = v;
		}
	}
}
inline int sol(int up[], int pr[])
{
	int len = dep[pos[rot]], ans = len;
	for (int i = 1; i <= len; i++) b[i] = 0;
	vis.reset(); fill(q + 1, q + 1 + cnt, 0);
	auto ins = [&](int u, int w)
		{
			while (u != 1 && !q[u])
			{
				int x = min(w, dep[u]);
				q[u] = ~b[x], b[x] = u, u = up[u];
			}
		};
	ins(pos[rot], len);
	for (int i = len; i; i--)
		while (b[i])
		{
			int r = b[i], u = r;
			b[i] = ~q[r];
			if (vis[r]) continue;
			while (1)
			{
				vis[u] = 1;
				if (ed[u]) ans = i, ins(u, i);
				while (1)
				{
					while (hd[u] && vis[hd[u]]) hd[u] = nxt[hd[u]];
					if (hd[u] || u == r) break;
					u = pr[u];
				}
				if (!hd[u]) break;
				int v = hd[u]; hd[u] = nxt[v], u = v;
			}
		}
	for (int i = 1; i <= n; i++) if (!vis[pos[i]]) return 0;
	return ans;
}
int main()
{
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++) l[i] = m + 1, cin >> s + l[i], r[i] = (m += strlen(s + l[i])), rot = r[i] - l[i] < r[rot] - l[rot] ? i : rot;
	if (n == 1) return cout << m, 0;
	build();
	ans = sol(top, fa);
	if (ans == 0) return cout << 0, 0;
	fill(hd + 1, hd + cnt + 1, 0);
	for (int i = 2; i <= cnt; i++) if (top[i] != 1) nxt[i] = hd[top[i]], hd[top[i]] = i;
	ans = min(ans, sol(fa, top));
	cout << ans;
	return 0;
}