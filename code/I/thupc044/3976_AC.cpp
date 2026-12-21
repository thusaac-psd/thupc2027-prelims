#include<bits/stdc++.h>
#define int long long
#define pii pair<int , int>
#define mp make_pair
#define X first
#define Y second
using namespace std;

int T;
pii p1 , p2 , p3 , q1 , q2 , q3;
pii operator +(pii x , pii y){ return mp(x.X + y.X , x.Y + y.Y); }
pii& operator -= (pii& x , pii y){ x.X -= y.X , x.Y -= y.Y; return x; }
pii operator -(pii x){ return mp(-x.X , -x.Y); }
pii operator -(pii x , pii y){ return mp(x.X - y.X , x.Y - y.Y); }
pii operator *(pii x , int y){ return mp(x.X * y , x.Y * y); }
int D(pii x , pii y){ return x.X * y.Y - x.Y * y.X; }

signed main(){
	// freopen("data.in" , "r" , stdin) , freopen("data.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>T;
	while(T--){
		cin>>p1.X>>p1.Y>>p2.X>>p2.Y>>p3.X>>p3.Y;
		cin>>q1.X>>q1.Y>>q2.X>>q2.Y>>q3.X>>q3.Y;
		p2 -= p1 , p3 -= p1 , q2 -= q1 , q3 -= q1 , q1 -= p1;
		pii u = p2 + p3 , v = p3 * 2 - p2;
		int d = D(u , v) , d1 = D(u , q1) , d2 = D(v , q1);
		if(d1 % d || d2 % d){ cout<<"NO\n"; continue; }
		int ans = 0;
		if(q3 == p3) ans = q2 == p2 || q2 == p3 - p2;
		if(q3 == p2 - p3) ans = q2 == p2 || q2 == -p3;
		if(q3 == -p2) ans = q2 == -p3 || q2 == p3 - p2;
		cout<<(ans ? "YES\n" : "NO\n");
	}

	return 0;
}