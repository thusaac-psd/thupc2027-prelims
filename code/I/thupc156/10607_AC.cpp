#include <bits/stdc++.h>
#define ll long long
#define fi first
#define sd second
#define pb push_back 
using namespace std;
const int N=1e6+10,M=1010;
int ans=0;
ll ax[4],bx[4],ay[4],by[4],cntx[4],cnty[4],qx[4],qy[4];
void update(int p) {
	ax[p]=ax[0]+ax[1]+ax[2]-2*ax[p],ay[p]=ay[0]+ay[1]+ay[2]-2*ay[p];
}
ll gcd(ll x,ll y) {
	if (x==0) return y;
	else if (y==0) return x;
	else return __gcd(x,y);
}
int check() {
	ll ckx=bx[0]-ax[0],cky=by[0]-ay[0];
	for (int i=1;i<3;i++)
	{
		ll cntx=bx[i]-ax[i],cnty=by[i]-ay[i];
//		cout<<ckx<<' '<<cky<<' '<<cntx<<' '<<cnty<<'\n'; 
		if (cntx!=ckx || cnty!=cky) return 0;
	}
//	cout<<ckx<<' '<<cky<<'\n' 
	for (int i=0;i<1;i++)
	{
		for (int j=0;j<3;j++) cntx[j]=ax[j],cnty[j]=ay[j];
		update(1),update(2),update(0),update(2);
		qx[0]=ax[i]-cntx[i],qy[0]=ay[i]-cnty[i];
		for (int j=0;j<3;j++) ax[j]=cntx[j],ay[j]=cnty[j];
		update(2),update(0),update(1),update(0);
		qx[1]=ax[i]-cntx[i],qy[1]=ay[i]-cnty[i];
		for (int j=0;j<3;j++) ax[j]=cntx[j],ay[j]=cnty[j];
//		cout<<qx[0]<<' '<<qy[0]<<' '<<qx[1]<<' '<<qy[1]<<'\n'; 
		ll x=bx[i]-ax[i],y=by[i]-ay[i];
		__int128 D=(__int128)qx[0]*qy[1]-(__int128)qx[1]*qy[0];
		if (D!=0)
		{
			__int128 cnt1=(__int128)qy[1]*x-(__int128)qx[1]*y,cnt2=(__int128)qx[0]*y-(__int128)qy[0]*x;
			if (cnt1%D!=0 || cnt2%D!=0) return 0;
		}
		else if (D==0 && qx[0]==0 && qx[1]==0 && qy[0]==0 && qy[1]==0)
		{
			if (x!=0 || y!=0) return 0;
		}
		else
		{
			ll z=gcd(gcd(qx[0],qx[1]),gcd(qy[0],qy[1]));
			if ((__int128)qx[0]*y!=(__int128)qy[0]*x || (__int128)qx[1]*y!=(__int128)qy[1]*x || x%z!=0 || y%z!=0) return 0;
		}
	}
	return 1;
}
void work(int x,int y) {
	if (check()) ans=1; 
	update(x),update(y); 
} 
void solve() {
	ans=0;
	for (int i=0;i<3;i++) cin>>ax[i]>>ay[i];
	for (int i=0;i<3;i++) cin>>bx[i]>>by[i];
	work(0,2);
	work(1,0);
	work(2,1);
//	cout<<ax[0]<<' '<<ay[0]<<' '<<ax[1]<<' '<<ay[1]<<' '<<ax[2]<<' '<<ay[2]<<'\n'; 
	update(0);
//	cout<<ax[0]<<' '<<ay[0]<<' '<<ax[1]<<' '<<ay[1]<<' '<<ax[2]<<' '<<ay[2]<<'\n'; 
	work(2,1);
	work(0,2);
	work(1,0);
	if (ans) cout<<"YES\n";
	else cout<<"NO\n";
}
int main() {
	ios::sync_with_stdio(0),cin.tie(0);
	int t;
	cin>>t;
	while (t--) solve();
	return 0;
} 