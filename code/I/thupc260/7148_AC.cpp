#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e5 + 5;
mt19937_64 Rand(time(0));
int x[4], y[4], u[4], v[4], a[4], b[4], c[4], d[4], sa[4], sb[4], sc[4], sd[4], id[4], cs1[4], cs2[4];
void Yes(){
	cout << "Yes\n";
}
void No(){
	cout << "No\n";
}
void cz(int s){
	x[s] = x[1] + x[2] + x[3] - x[s] * 2;
	y[s] = y[1] + y[2] + y[3] - y[s] * 2;
}
void solve(){
	cin >> x[1] >> y[1] >> x[2] >> y[2] >> x[3] >> y[3];
	cin >> u[1] >> v[1] >> u[2] >> v[2] >> u[3] >> v[3];
	a[1] = x[1] - x[2]; a[2] = x[2] - x[3]; a[3] = x[3] - x[1];
	b[1] = y[1] - y[2]; b[2] = y[2] - y[3]; b[3] = y[3] - y[1];
	c[1] = u[1] - u[2]; c[2] = u[2] - u[3]; c[3] = u[3] - u[1];
	d[1] = v[1] - v[2]; d[2] = v[2] - v[3]; d[3] = v[3] - v[1];
	for(int i = 1; i <= 3; i++)	id[i] = i;
	bool flag = false;
	do{
		flag = true;
		for(int i = 1; i <= 3; i++){
			if(a[id[i]] != c[i] || b[id[i]] != d[i]){
				flag = false;
				break;
			}
		}
		if(flag)	break;
	}while(next_permutation(id + 1, id + 4));
	if(!flag){
		No();
		return;
	}
	if(id[1] == 1 && id[2] == 3 && id[3] == 2)	cz(3);
	if(id[1] == 2 && id[2] == 1 && id[3] == 3)	cz(2);
	if(id[1] == 2 && id[2] == 3 && id[3] == 1)	cz(3), cz(2);
	if(id[1] == 3 && id[2] == 1 && id[3] == 2)	cz(2), cz(3);
	if(id[1] == 3 && id[2] == 2 && id[3] == 1)	cz(1);
	int csx = u[1] - x[1], csy = v[1] - y[1];
	cs1[1] = x[2] + x[3] - x[1] * 2; cs1[2] = x[1] + x[3] - x[2] * 2; cs1[3] = x[1] + x[2] - x[3] * 2;
	cs2[1] = y[2] + y[3] - y[1] * 2; cs2[2] = y[1] + y[3] - y[2] * 2; cs2[3] = y[1] + y[2] - y[3] * 2;
	int now1 = cs1[2] * cs2[1] - cs1[1] * cs2[2];
	if(now1){
		int t1 = csx * cs2[1] - csy * cs1[1];
		if(t1 % now1 != 0){
			No();
			return;
		}
		int t2 = csx * cs2[2] - csy * cs1[2];
		if(t2 % now1 != 0){
			No();
			return;
		}
	}
	Yes();
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cout << fixed << setprecision(12);
	// init();
	// int _; cin >> _;
	int T = 1;
	cin >> T;
	while(T--)	solve();
	return 0;
}