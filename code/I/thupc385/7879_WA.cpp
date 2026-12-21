#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;

int T;
int ex1,ey1,ex2,ey2,eu1,ev1,eu2,ev2,eu3,ev3;
bool b=0;
pii solve(int u,int v){
	int D0=ex1*ey2-ex2*ey1,D1=u*ey2-v*ex2,D2=v*ex1-u*ey1;
	if(D1%D0||D2%D0) b=1;
	return make_pair(D1/D0,D2/D0);
}
bool check(){
	if((ex1==eu1&&ey1==ev1||ex1==eu2&&ey1==ev2||ex1==eu3&&ey1==ev3)&&(ex2==eu1&&ey2==ev1||ex2==eu2&&ey2==ev2||ex2==eu3&&ey2==ev3)) return 1;
	if((ex1==-eu1&&ey1==-ev1||ex1==-eu2&&ey1==-ev2||ex1==-eu3&&ey1==-ev3)&&(ex2==-eu1&&ey2==-ev1||ex2==-eu2&&ey2==-ev2||ex2==-eu3&&ey2==-ev3)) return 1;
	return 0;
}
signed main(){
	int x1,x2,x3,y1,y2,y3,u1,u2,u3,v1,v2,v3;
	scanf("%lld",&T);
	while(T--){
		b=0;
		scanf("%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld%lld",&x1,&y1,&x2,&y2,&x3,&y3,&u1,&v1,&u2,&v2,&u3,&v3);
		ex1=x2-x1,ey1=y2-y1,ex2=x3-x1,ey2=y3-y1;
		eu1=u2-u1,ev1=v2-v1,eu2=u3-u1,ev2=v3-v1,eu3=u3-u2,ev3=v3-v2;
		if(!check()){
			printf("No\n");
			continue;
		}
		pii q1=solve(u1-x1,v1-y1),q2=solve(u2-x1,v2-y1),q3=solve(u3-x1,v3-y1);
		if(b==1){
			printf("No\n");
			continue;
		}
		if((q1.first-q1.second)%3==0&&(q2.first-1-q2.second)%3==0&&(q3.first-q3.second+1)%3==0) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}