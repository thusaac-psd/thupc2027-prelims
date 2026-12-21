#include<bits/stdc++.h>
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define pii pair<long long, long long>
#define ll long long
#define y1 y114514
using namespace std;
ll x[3], y[3];
ll u[3], v[3];
__int128 Crss(pii a, pii b) {
	return (__int128)a.fi * (__int128)b.se - (__int128)a.se * (__int128)b.fi; 
}
int main() {
	int T; cin >> T;
	while(T--) {
		for(int i = 0; i < 3; i++)
			cin >> x[i] >> y[i];
		for(int i = 0; i < 3; i++)
			cin >> u[i] >> v[i];
		pii X = mp(x[1] - x[0], y[1] - y[0]);
		pii Y = mp(x[2] - x[1], y[2] - y[1]);
		pii Z = mp(x[0] - x[2], y[0] - y[2]);
		pii U = mp(u[1] - u[0], v[1] - v[0]);
		pii V = mp(u[2] - u[1], v[2] - v[1]);
		pii W = mp(u[0] - u[2], v[0] - v[2]);
		multiset<pii> A, B;
		A.insert(X); A.insert(Y); A.insert(Z);
		B.insert(U); B.insert(V); B.insert(W);
		if(A != B) {
			cout << "No" << endl;
			continue;
		}
		U = mp(X.fi - Y.fi, X.se - Y.se);
		V = mp(Y.fi - Z.fi, Y.se - Z.se);
		W = mp(u[0] - x[0], v[0] - y[0]);
		__int128 pr1 = Crss(U, V), pr2 = Crss(V, W), pr3 = Crss(W, U);
		if(pr2 % pr1 != 0 || pr3 % pr1 != 0) {
			cout << "No" << endl;
			continue;
		}
		cout << "Yes" << endl;
	}

	return 0;
}
