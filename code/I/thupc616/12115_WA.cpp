#include <bits/stdc++.h>
using namespace std;
#define int long long
using PII = pair<int,int>;
PII get_k(PII a , PII b){
	return {b.first - a.first , b.second - a.second};
}
PII p[3] , q[3];
void out(PII x){
	cout << "{" << x.first << "," << x.second << "}" << endl;
}
bool t(){
	int delta = 0;
	for(; delta < 3; delta++){
		for(int i = 0; i < 3; i++){
			int nxt = i + delta;
			// out(get_k(p[i],p[(i+1)%3]));
			// out(get_k(q[nxt%3],q[(nxt+1)%3]));
			if(get_k(p[i],p[(i+1)%3])!=get_k(q[nxt%3],q[(nxt+1)%3])) goto cont;
		}
		break ;
	cont:;
	}
	// cout << "delta:" << delta << endl;
	if(delta > 2) return 0;
	PII fq[3];
	for(int i = 0; i < 3; i++){
		fq[i] = q[(i+delta)%3];
	}
	// out(get_k(p[0],q[0]));
	// out(get_k(p[0],p[1]));
	// out(get_k(p[1],p[2]));
	// out(p[0]);
	// out(fq[0]);
	auto [dx , dy] = get_k(p[0],fq[0]);
	auto [dx0 , dy0] = get_k(p[1],p[2]);
	auto [dx1 , dy1] = get_k(p[0],p[1]);
	// if(!(dy1 * dx0 - dx1 * dy0)) return 0;
	// int b = (dx0 * dy - dx * dy0) / (dy1 * dx0 - dx1 * dy0);
	// if((dx0 * dy - dx * dy0) % (dy1 * dx0 - dx1 * dy0)) return 0;
	// if(!dx0) return 0;
	// int a = (dx - b * dx1) / dx0;
	// if((dx - b * dx1) % dx0) return 0;
	int ndx0 = dx0 * dy0 , ndx1 = dy0 * dx1 , ndx = dx * dy0;
	int ndy0 = dy0 * dx0 , ndy1 = dx0 * dy1 , ndy = dy * dx0;
	if(ndx1-ndy1 == 0 || (!dx0 && !dy0)) return 0;
	if((ndx-ndy)%(ndx1-ndy1)) return 0;
	int b = (ndx-ndy)/(ndx1-ndy1);
	int a;
	if(dx0){
		if((dx - b * dx1) % dx0) return 0;
		a = (dx - b * dx1) / dx0;
	}else{
		if((dy - b * dy1) % dy0) return 0;
		a = (dy - b * dy1) / dy0;
	}
	int t = a + b;
	t %= 3;
	t += 3;
	t %= 3;
	// cout << "t: " << t;
	return (t == delta);
}
bool solve(){
	for(int i = 0; i < 3; i++){
		cin >> p[i].first >> p[i].second;
	}
	for(int i = 0; i < 3; i++){
		cin >> q[i].first >> q[i].second;
	}
	if(t()) return 1;
	q[0].first = q[1].first + q[2].first - q[0].first;
	q[0].second = q[1].second + q[2].second - q[0].second;
	if(t()) return 1;
	return 0;
}
signed main(){
	int t;
	cin >> t;
	string ans[2] = {"no","yes"};
	while(t--) cout << ans[solve()] << "\n";
}