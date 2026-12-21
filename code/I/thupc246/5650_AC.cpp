#include<bits/stdc++.h>
using namespace std;

#define int long long
#define ll __int128
#define fi first
#define se second
struct dt {
	int x,y;
};
dt operator -(dt a,dt b) {
	return {a.x-b.x,a.y-b.y};
}
dt operator -(dt a) {
	return {-a.x,-a.y};
}
ll mul(dt a,dt b) {
	return (ll)a.x*b.y-(ll)a.y*b.x;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	 
	int T; cin>>T;
	while(T--) {
		dt p[3],q[3];
		for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
		for(int i=0;i<3;i++) cin>>q[i].x>>q[i].y;
		dt A=p[1]-p[0],B=p[2]-p[0];
		dt X=q[1]-q[0],Y=q[2]-q[0];
		pair<dt,dt> w[6]={{A,B},{-B,-A},{B-A,B},{A,A-B},{B-A,-A},{-B,A-B}};
		
		bool fl=0;
		for(int i=0;i<6;i++) {
			if(X.x==w[i].fi.x&&X.y==w[i].fi.y&&Y.x==w[i].se.x&&Y.y==w[i].se.y) {
				fl=1;
				break;
			}
		}
		
		if(!fl) {
			cout<<"No\n";
			continue;
		}
		dt t=q[0]-p[0];
		ll d=mul(A,B);
		ll a=mul(t,B),b=mul(A,t);
		if(a%d!=0||b%d!=0) {
			cout<<"No\n";
			continue;
		}
		
		a/=d; b/=d;
		if((a-b)%3==0) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
} 