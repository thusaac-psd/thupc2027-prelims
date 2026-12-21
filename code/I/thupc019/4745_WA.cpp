#include<bits/stdc++.h>
#define N 100005
#define ll long long
#define fi first
#define se second
using namespace std;
ll dist(ll x1,ll y1,ll x2,ll y2){
	return (x1-y1)*(x1-y1)+(x2-y2)*(x2-y2);
}struct node{
	ll x,y;
}p[3],q[3];
node operator+(node x,node y){return node{x.x+y.x,x.y+y.y};}
node operator-(node x,node y){return node{x.x-y.x,x.y-y.y};}
void solve(){
	for(int i=0;i<3;i++)cin>>p[i].x>>p[i].y;
	for(int i=0;i<3;i++)cin>>q[i].x>>q[i].y;
	for(int i=0;i<3;i++){
		ll a1=dist(p[i].x,p[i].y,p[(i+1)%3].x,p[(i+1)%3].y);
		ll a2=dist(q[i].x,q[i].y,q[(i+1)%3].x,q[(i+1)%3].y);
		if(a1!=a2){
			cout<<"No\n";
			return;
		}
	}for(int i=0;i<3;i++){
		node v1=p[i]+p[i]-p[(i+1)%3]-p[(i+2)%3],v2=p[(i+1)%3]+p[(i+1)%3]-p[i]-p[(i+2)%3],v3=q[i]-p[i];
		ll o=v1.x*v2.y-v2.x*v1.y;
		ll p1=v3.x*v2.y-v3.y*v2.x,p2=v1.x*v3.y-v1.y*v3.x;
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