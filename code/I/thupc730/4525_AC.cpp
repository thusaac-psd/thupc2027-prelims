#include<bits/stdc++.h>
using namespace std;
#define ll long long
struct Point{
	ll x,y;
	Point operator -(const Point& o)const{
		return {x-o.x,y-o.y};
	}
	bool operator <(const Point& o)const{
		return x!=o.x?x<o.x:y<o.y;
	}
	bool operator ==(const Point& o)const{
		return x==o.x&&y==o.y;
	}
};
inline ll cross(Point a,Point b){
	return a.x*b.y-a.y*b.x;
}
Point p[5],q[5];
void solve(){
	for(int i = 1;i<=3;i++) cin >> p[i].x >> p[i].y;
	for(int i = 1;i<=3;i++) cin >> q[i].x >> q[i].y;
	Point e1[3] = {p[3]-p[2],p[1]-p[3],p[2]-p[1]},e2[3] = {q[3]-q[2],q[1]-q[3],q[2]-q[1]};
	sort(e1,e1+3),sort(e2,e2+3);
	bool ok = false;
	for(int i = 0;i<3;i++){
		if(!(e1[i]==e2[i])) ok = true;
	}
	if(ok){
		cout << "No\n";
		return ;
	}
	Point a = p[2]-p[1],b = p[3]-p[1],w = q[1]-p[1];
	ll d = cross(a,b),na = cross(w,b),nb = cross(a,w);
	if(na%d!=0||nb%d!=0){
		cout << "No\n";
		return ;
	}
	ll ap = na/d,bt = nb/d;
	if((ap%3-bt%3)%3==0) cout << "Yes\n";
	else cout << "No\n";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}