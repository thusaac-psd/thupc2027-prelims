#include <iostream>
#include <algorithm>
#include <deque>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 2e5 + 5;
deque<int> pp[60][60];//沿用M2 M3实现方案模拟
pii cnt[60][60];//(a2,a3)的(M2,M3)次数
int T, mp[60][60]/*(a2,a3)人数*/,xs[N],ys[N]; ll a[N], sum; bool chk;
pii div(ll x) {
	int cnt1 = 0, cnt2 = 0;
	while (x % 2 == 0)x /= 2, ++cnt1;
	while (x % 3 == 0)x /= 3, ++cnt2;
	chk = x == 1;
	return pii(cnt1, cnt2);
}
bool solve() {
	int n;
	cin >> n;
	sum = 0;
	for (int i = 1; i <= n; ++i)cin >> a[i], sum+=a[i];
	int sx = 0,sy = 0;
	for (int i = 1; i <= n; ++i){
		if(sum%a[i]!=0) return false;
		auto [x,y] = div(sum/a[i]);
		if(!chk) return false;
		xs[i] = x,ys[i] = y;
		sx = max(sx,x),sy = max(sy,y);
	}
	if(sx>=n||2*sy>=n) return false;
	for(int x = 0;x<=sx;x++){
		for(int y = 0;y<=sy;y++){
			mp[x][y] = 0,cnt[x][y] = {0,0},pp[x][y].clear();
		}
	}
	for(int i = 1;i<=n;i++) mp[xs[i]][ys[i]]++,pp[xs[i]][ys[i]].push_back(i);
	for(int y = sy;y>=1;y--){
		ll need = 0;
		for(int x = 0;x<=sx;x++){
			ll dif = 2*need-mp[x][y];
			ll nxt = dif>=0?dif:(dif%3+3)%3;
			if(nxt>n) return false;
			ll q = (mp[x][y]+nxt-2*need)/3;
			cnt[x][y] = {need,q};
			mp[x][y-1]+=q;
			need = nxt;
		}
		if(need) return false;
	}
	for(int x = sx;x>=1;x--){
		if(mp[x][0]%2!=0) return false;
		cnt[x][0].first = mp[x][0]/2;
		mp[x-1][0]+=cnt[x][0].first;
	}
	if(mp[0][0]!=1) return false;
	int op = 0;
	for(int x = 0;x<=sx;x++){
		for(int y = 0;y<=sy;y++){
			op+=cnt[x][y].first+cnt[x][y].second;
		}
	}
	cout << "Yes\n" << op << '\n';
	for(int y = sy;y>=0;y--){
		for(int x = sx;x>=0;x--){
			auto &v = pp[x][y];
			for(int k = 1;k<=cnt[x][y].first;k++){
				int i = v.front();v.pop_front();
				int j = v.front();v.pop_front();
				cout << 2 << " " << i << " " << j << '\n';
				pp[x-1][y].push_back(min(i,j));
			}
			for(int k = 1;k<=cnt[x][y].second;k++){
				int i = v.front();v.pop_front();
				int j = v.front();v.pop_front();
				int l = v.front();v.pop_front();
				cout << 3 << " " << i << " " << j << " " << l << '\n';
				pp[x][y-1].push_back(min({i,j,l}));
			}
		}
	}
	return true;
}
signed main() {
	ios::sync_with_stdio(0), cin.tie(0);
	int T;
	cin >> T;
	while(T--){
		if(!solve()) cout << "No\n";
	}
	return 0;
}