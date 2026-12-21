#include<bits/stdc++.h>
#define ll long long
using namespace std;
// const int N=;
struct Node{
	ll x,y;
	Node(ll x1=0,ll y1=0){
		x=x1,y=y1;
	}
	void in(){
		cin>>x>>y;
	}
	Node operator+(const Node u)const{
		return Node(x+u.x,y+u.y);
	}
	Node operator-(const Node u)const{
		return Node(x-u.x,y-u.y);
	}
	bool mo(Node d){
		if(d.x==0&&x>0)return 0;
		if(d.y==0&&y>0)return 0;
		if(d.x==0&&d.y==0)return 1;
		if(d.x==0&&y%d.y==0)return 1;
		if(d.y==0&&x%d.x==0)return 1;
		return x%d.x==0&&y%d.y==0;
	}
	Node operator/(const Node d)const{
		return Node(d.x?x/d.x:0,d.y?y/d.y:0);
	}
	bool operator==(const Node d)const{
		return x==d.x&&y==d.y;
	}
}p1,p2,p3,q1,q2,q3;
bool solve(ll x1,ll x2,ll bx,ll y1,ll y2,ll by,ll &a,ll &b){
	if((y2*bx-x2*by)%(x1*y2-x2*y1)||(y1*bx-x1*by)%(x2*y1-x1*y2))return 0;
	a=(y2*bx-x2*by)/(x1*y2-x2*y1);
	b=(y1*bx-x1*by)/(x2*y1-x1*y2);
	return 1;
}
bool check(Node p1,Node p2,Node p3){
	Node d=p2-p1+p3-p1;
	if(q1-p1==q2-p2&&q1-p1==q3-p3){
		ll a,b,c,d;
		if(!solve((p2-p1).x,(p3-p1).x,(q1-p1).x,(p2-p1).y,(p3-p1).y,(q1-p1).y,a,b))return 0;
		if(!solve(1,2,a,1,-1,b,c,d))return 0;
		return 1;
	}
	return 0;
}
void work(){
	p1.in();p2.in();p3.in();
	q1.in();q2.in();q3.in();
	if(check(p1,p2,p3)){
		puts("Yes");return;
	}
	if(check(p2+p3-p1,p2,p3)){
		puts("Yes");return;
	}
	if(check(p1,p1+p3-p2,p3)){
		puts("Yes");return;
	}
	if(check(p1,p2,p1+p2-p3)){
		puts("Yes");return;
	}
	if(check(p1,p1+p1+p2-p3-p2,p1+p2-p3)){
		puts("Yes");return;
	}
	if(check(p1,p1+p3-p2,p1+p1+p3-p2-p3)){
		puts("Yes");return;
	}
	puts("No");
}
int _;
int main(){
	cin>>_;
	// _=1;
	while(_--){
		work();
	}
	return 0;
}
/*
1
0 0 2 0 0 2
2 2 4 2 2 4

7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/