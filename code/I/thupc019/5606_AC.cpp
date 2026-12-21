#include<bits/stdc++.h>
#define N 100005
#define ll long long
#define fi first
#define se second
#define u128 __int128
using namespace std;
ll dist(ll x1,ll y1,ll x2,ll y2){
	return (x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
}struct node{
	ll x,y;
}p[3],q[3];
node operator+(node x,node y){return node{x.x+y.x,x.y+y.y};}
node operator-(node x,node y){return node{x.x-y.x,x.y-y.y};}
void solve(){
	for(int i=0;i<3;i++)cin>>p[i].x>>p[i].y;
	for(int i=0;i<3;i++)cin>>q[i].x>>q[i].y;map<ll,int>ma;
	for(int i=0;i<3;i++){
		ll a1=dist(p[i].x,p[i].y,p[(i+1)%3].x,p[(i+1)%3].y);
		ll a2=dist(q[i].x,q[i].y,q[(i+1)%3].x,q[(i+1)%3].y);
		ma[a1]++;ma[a2]--;
	}for(auto vv:ma)if(vv.se!=0){
		cout<<"No\n";
		return;
	}
	for(int i=0;i<3;i++){
		node v1=p[i]+p[i]-p[(i+1)%3]-p[(i+2)%3],v2=p[(i+1)%3]+p[(i+1)%3]-p[i]-p[(i+2)%3],v3=q[i]-p[i];
		u128 o=(u128)v1.x*(u128)v2.y-(u128)v2.x*v1.y;
		u128 p1=(u128)v3.x*v2.y-(u128)v3.y*(u128)v2.x,p2=(u128)v1.x*v3.y-(u128)v1.y*v3.x;
		if(p1%o!=0||p2%o!=0){
			cout<<"No\n";
			return;
		}
	}cout<<"Yes\n";
} 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	cin>>t;
	while(t--)solve();
	return 0;
}