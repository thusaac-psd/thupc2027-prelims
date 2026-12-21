#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long
int t,p[3][2],q[3][2];
ll calc(ll a,ll b,ll c,ll d){
	return a*d-b*c;
}
void solve(){
	for(int i=0;i<3;i++) cin>>p[i][0]>>p[i][1];
	for(int i=0;i<3;i++) cin>>q[i][0]>>q[i][1];
	int dx1=p[1][0]-p[0][0],dy1=p[1][1]-p[0][1];
	int dx2=p[2][0]-p[0][0],dy2=p[2][1]-p[0][1];
	int fx1=q[1][0]-q[0][0],fy1=q[1][1]-q[0][1];
	int fx2=q[2][0]-q[0][0],fy2=q[2][1]-q[0][1];
	ll e[3][2]={{dx1,dy1},{dx2-dx1,dy2-dy1},{-dx2,-dy2}};
	ll f[3][2]={{fx1,fy1},{fx2-fx1,fy2-fy1},{-fx2,-fy2}};
	for(int i=0;i<3;i++){
		bool flg=0;
		for(int j=0;j<3;j++){
			if(e[i][0]==f[j][0]&&e[i][1]==f[j][1]) flg=1;
		}
		if(!flg){cout<<"No\n";return;}
	}
	ll d=calc(dx1,dy1,dx2,dy2);
	ll tx=q[0][0]-p[0][0],ty=q[0][1]-p[0][1];
	ll x=calc(tx,ty,dx2-dx1,dy2-dy1),y=calc(dx1,dy1,tx,ty);
	if(x%d||y%d){cout<<"No\n";return;}
	if(((x/d)+(y/d))%3){cout<<"No\n";return;}
	cout<<"Yes\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>t;
	while(t--) solve();
	return 0;
}