#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
int qwq,x[3],y[3],u[3],v[3];
bool chk(){
	vector<pair<int,int>> v1,v2;
	int st = -1;
	for(int _ = 0;_ < 3;_++){
		for(int i : {0,1,2}){
			int j = (i + 1) % 3;
			v1.push_back({x[i] - x[j],y[i] - y[j]});
			v2.push_back({u[i] - u[j],v[i] - v[j]});
		}
		bool flg = true;
		for(int i = 0;i < 3;i++)flg &= (v1[i] == v2[(i + _) % 3]);
		if(flg)st = _;
	}
	if(st == -1)return false;
	// cout << st << endl;
	int dx1 = x[1] - x[0],dy1 = y[1] - y[0];
	int dx2 = x[2] - x[0],dy2 = y[2] - y[0];
	int r = u[st] - x[0],s = v[st] - y[0];
	int d = dx2 * dy1 - dx1 * dy2;
	if((r * dy1 - s * dx1) % d)return false;
	if((r * dy2 - s * dx2) % d)return false;
	int c2 = (r * dy1 - s * dx1) / d,c1 = -(r * dy2 - s * dx2) / d;
	// cout << c1 << " " << c2 << endl;
	return ((c1 + 2 * c2) % 3 + 3) % 3 == st;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> qwq;
	while(qwq--){
		for(int i : {0,1,2})cin >> x[i] >> y[i];
		for(int i : {0,1,2})cin >> u[i] >> v[i];
		if(chk())cout << "Yes\n";
		else{
			x[2] = x[0] + x[1] - x[2];
			y[2] = y[0] + y[1] - y[2];
			if(chk())cout << "Yes\n";
			else cout << "No\n";
		}
	}
}