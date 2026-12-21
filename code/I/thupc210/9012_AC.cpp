#include <bits/stdc++.h>
using namespace std;
int T;
namespace myspace{
	#define int __int128
	#define ll long long
	ll cx[10], cy[10]; 
	int x[10], y[10], xa, ya, xb, yb, xc, yc;
	bool Same(){
		return x[0] == x[3] && y[0] == y[3] && x[1] == x[4] && y[1] == y[4] && x[2] == x[5] && y[2] == y[5];
	}
	void Flip(int i, int j, int k){
		x[k] = x[i]+x[j]-x[k];
		y[k] = y[i]+y[j]-y[k];
		return;
	}
	int Abs(int x){
		if(x > 0) return x;
		return -x;
	}
	void solve(){
		for(int i = 0; i < 6; i++){
			cin >> cx[i] >> cy[i];
			x[i] = cx[i];
			y[i] = cy[i];
		}
		xa = 2*x[1]-x[2]-x[0];
		ya = 2*y[1]-y[2]-y[0];
		xb = 2*x[2]-x[1]-x[0];
		yb = 2*y[2]-y[1]-y[0];
		xc = x[3]-x[0];
		yc = y[3]-y[0];
		if(xb*ya-yb*xa == 0 || Abs(xc*ya-yc*xa)%Abs(xb*ya-yb*xa)){
			cout << "No\n";
			return;
		}
		if(xa*yb-ya*xb == 0 || Abs(xc*yb-yc*xb)%Abs(xa*yb-ya*xb)){
			cout << "No\n";
			return;
		}
		int delx = x[3]-x[0], dely = y[3]-y[0];
		for(int i = 0; i < 3; i++){
			x[i] += delx;
			y[i] += dely;
		}
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 1, 2);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 2, 1);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 1, 2);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 2, 1);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 1, 2);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		Flip(0, 2, 1);
		if(Same()){
			cout << "Yes\n";
			return;
		}
		cout << "No\n";
		return;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> T;
	while(T--) myspace::solve();
	return 0;
}
/*
1000000000 -1000000000 -1000000000 1000000000 1 1
1000000000 -1000000000 2000000001 -1999999999 1 1
*/