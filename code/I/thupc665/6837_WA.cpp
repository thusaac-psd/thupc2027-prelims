#include<bits/stdc++.h>
#define int long double
#define pii pair<long double,long double>
#define endl "\n"
using namespace std;
int _x1,x2,x3,_y1,y2,y3;
int x11,x12,x13,y11,y12,y13;
bool flag = false;
bool equal(int a,int b){return abs(a-b)<0.1;}
void solve(int xa,int ya,int xb,int yb,int xc,int yc){
	pii V1 = {x2-_x1,y2-_y1};
	pii V2 = {x3-_x1,y3-_y1};
	pii A = {V1.first+V2.first,V1.second+V2.second};
	pii B = {V1.first*2-V2.first,V1.second*2-V2.second};
	int p = A.first,s = A.second,q = B.first,t = B.second;
	int kx = xa-_x1;
	int ky = ya-_y1;
	int a,b;
	if(equal(s*q,t*p)){
		if(equal(q*ky,t*kx)){a = 0;}
		else return;
	}
	else {a = (q*ky-t*kx)/(s*q-t*p);}
	if(equal(s*q,t*p)){
		if(equal(p*ky,s*kx)){b = 0;}
		else return;
	}
	else {b = (p*ky-s*kx)/(-s*q+t*p);}
	a = abs(a);b = abs(b);
	long long temp = a+0.0001;
	if(!equal(a,(int)temp))return;
	temp = b+0.0001;
	if(!equal(b,(int)temp))return;
	
	//cout <<"a"<< endl;
	
	int V1x = V1.first;int V1y = V1.second;
	int V2x = V2.first;int V2y = V2.second;
	int V3x = xb-xa;int V3y = yb-ya;
	int V4x = xc-xa;int V4y = yc-ya;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
	V2x = V1x - V2x;
	V2y = V1y - V2y;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
	V1x = V2x - V1x;
	V1y = V2y - V1y;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
	V2x = V1x - V2x;
	V2y = V1y - V2y;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
	V1x = V2x - V1x;
	V1y = V2y - V1y;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
	V2x = V1x - V2x;
	V2y = V1y - V2y;
	//cout << V1x <<" "<< V1y <<" "<< V2x <<" "<< V2y <<" "<< V3x <<" "<< V3y <<" "<< V4x <<" "<< V4y <<" "<< endl;
	if(equal(V3x,V1x) and equal(V4x,V2x) and equal(V3y,V1y) and equal(V4y,V2y)){flag = true;return;}
}
signed main(){
	int T;cin >> T;
	while(T --){
		flag = false;
		cin >> _x1 >> _y1 >> x2 >> y2 >> x3 >> y3;
		cin >> x11 >> y11 >> x12 >> y12 >> x13 >> y13;
		solve(x11,y11,x12,y12,x13,y13);
		if(flag)cout << "Yes"<< endl;
		else cout << "No"<< endl;
	}
	return 0;
}