#include <bits/stdc++.h>
#define ll long long
using namespace std;
struct point{
	ll x, y;
}p1, p2, p3, q1, q2, q3;
ll T;
void input(point &p){
	int x, y;
	cin >> x >> y;
	p.x = x; p.y = y;
}
ll d2(point p, point q){
	return (p.x-q.x)*(p.x-q.x)+(p.y-q.y)*(p.y-q.y);
}
bool check(point a, point b, point c){
	ll t1 = d2(a, b), t2 = d2(a, c), t3 = d2(b, c);
	ll t4 = d2(q1, q2), t5 = d2(q1, q3), t6 = d2(q2, q3);
	if((t1!=t4) || (t2!=t5) || (t3!=t6)){
		return false;
	}
	ll S1 = q1.x-a.x, S2 = q1.y-a.y;
	ll X1 = a.x-c.x, X2 = a.x-b.x;
	ll Y1 = a.y-c.y, Y2 = a.y-b.y;
	ll X, Y;
	if(!(X1*Y2-Y1*X2)){
		if((Y2*S1-X2*S2)){
			return false;
		}
		X = 0;
	}else{
		if((Y2*S1-X2*S2)%(X1*Y2-Y1*X2)){
			return false;
		}
		X = (Y2*S1-X2*S2)/(X1*Y2-Y1*X2);
	} 
	if(!(X2*Y1-X1*Y2)){
		if((Y1*S1-X1*S2)){
			return false;
		}
		Y = 0;
	}else{
		if((Y1*S1-X1*S2)%(X2*Y1-X1*Y2)){
			return false;
		}
		Y = (Y1*S1-X1*S2)/(X2*Y1-X1*Y2);
	}
	if((X-Y)%3){
		return false;
	} 
	point p4;
	p4.x = b.x + X1*X + X2*Y;
	p4.y = b.y + Y1*X + Y2*Y;
	if(p4.x!=q2.x || p4.y!=q2.y){
		return false;
	}
	return true;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin >> T;
	while(T--){
		input(p1); input(p2); input(p3); 
		input(q1); input(q2); input(q3);
		if(check(p1, p2, p3)||check({p2.x+p3.x-p1.x,p2.y+p3.y-p1.y}, p2, p3)||check(p1, {p1.x+p3.x-p2.x,p1.y+p3.y-p2.y}, p3)||check(p1, p2,{p2.x+p1.x-p3.x,p2.y+p1.y-p3.y})){
			cout << "Yes\n";
		}else{
			cout << "No\n";
		}
	}
	return 0;
}