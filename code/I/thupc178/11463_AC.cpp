#include<bits/stdc++.h>
using namespace std;
struct P{
	int x,y;P operator-(){return {-x,-y};}
	void read(){scanf("%d%d",&x,&y);}
	P operator-(P t){return {x-t.x,y-t.y};}
	bool operator==(P t)const{return x==t.x&&y==t.y;}
	long long operator*(P t){return 1ll*x*t.y-1ll*y*t.x;}
}a,b,c,A,B,C;int T;
P chk(P x){return x.x<0||!x.x&&x.y<0?P{-x.x,-x.y}:x;}
int main(){
	for(scanf("%d",&T);T--;){
		a.read(),b.read(),c.read(),A.read(),B.read(),C.read();
		P u=B-A,v=C-A;A=A-a,B=b-a,C=c-a;
		P S[6][2]={{B,C},{C-B,C},{B,B-C},{C-B,-B},{-C,B-C},{-C,-B}};
		bool flag=0;for(auto p:S) flag|=p[0]==u&&p[1]==v;if(!flag){puts("No");continue;}
		if(B*C){auto x=B*C;puts(A*C%x||B*A%x||(A*C/x-B*A/x)%3?"No":"Yes");continue;}
		if(!B.x&&!B.y&&!C.x&&!C.y){puts(u.x||u.y||v.x||v.y?"No":"Yes");continue;}
		P d=B.x||B.y?B:C;int g=__gcd(abs(d.x),abs(d.y));d.x/=g,d.y/=g;
		auto f=[&](P x){return abs(d.x?x.x/d.x:x.y/d.y);};
		if(d*u||d*v||!d.x&&(u.x||v.x)||!d.y&&(u.y||v.y)||
			d.x&&(u.x%(2*d.x)||v.x%(2*d.x))||d.y&&(u.y%(2*d.y)||v.y%(2*d.y))) puts("No");
		else{int p=f(B),q=f(C);p=__gcd(p+q,3*__gcd(p,q));puts(f(u)%p||f(v)%p?"No":"Yes");}
	}
	return 0;
}
/*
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