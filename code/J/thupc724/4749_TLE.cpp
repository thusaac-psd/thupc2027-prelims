
#include <bits/stdc++.h>
using namespace std;

const int N = 1 << 20;

int fa[N],q[N];
unsigned char how[N];

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);

	int T;
	cin >> T;
	while(T--){
		int n;
		string s;
		cin >> n >> s;

		if(n > 20){
			cout << -1 << '\n';
			continue;
		}

		int m = 1 << n;
		int full = m-1;
		int tar = 0;

		for(int i = 0;i < n;i++){
			if(s[i] == '1') tar |= (1 << i);
		}

		fill(fa,fa+m,-2);

		int l = 0,r = 0;
		q[r++] = 0;
		fa[0] = -1;

		while(l < r && fa[tar] == -2){
			int x = q[l++];

			for(int i = 0;i < n;i++){
				int c = (x >> i)&1;
				int mask = c ? x : ((~x)&full);

				int y = x;
				int lm = mask & ((1 << i)-1);
				int rm = mask & (full ^ ((1 << (i+1))-1));

				if(lm){
					int p = 31-__builtin_clz((unsigned)lm);
					y ^= (1 << p);
				}

				if(rm){
					int p = __builtin_ctz((unsigned)rm);
					y ^= (1 << p);
				}

				y ^= (1 << i);

				if(fa[y] == -2){
					fa[y] = x;
					how[y] = i+1;
					q[r++] = y;
				}
			}
		}

		if(fa[tar] == -2){
			cout << -1 << '\n';
			continue;
		}

		int ans[25],cnt = 0;
		int x = tar;

		while(x != 0){
			ans[++cnt] = how[x];
			x = fa[x];
		}

		if(cnt > n-1){
			cout << -1 << '\n';
			continue;
		}

		cout << cnt << '\n';
		for(int i = cnt;i >= 1;i--){
			cout << ans[i] << " ";
		}
		cout << '\n';
	}
	return 0;
}
