#include<bits/stdc++.h>
#define ll long long
#define i128 __int128
#define y1 Y1
using namespace std;
int T;
ll x1,y1,x2,y2,x3,y3;
ll u1,v1,u2,v2,u3,v3,dx,dy;
ll p,q,A,B; 
bool fl;
void upd(){
	if(x2!=u2-u1||y2!=v2-v1) return;
	if(x3!=u3-u1||y3!=v3-v1) return;
	dx=u1-x1,dy=v1-y1;
	if(dx%3!=0||dy%3!=0) return;
	dx/=3,dy/=3; 
	p=(ll)x2*dy-(ll)dx*y2;
	q=(ll)x2*y3-(ll)x3*y2;
	if(p%q!=0) return;
	B=p/q;
	if(x2) if((dx-(i128)B*x3)%x2!=0) return;
	if(y2) if((dy-(i128)B*y3)%y2!=0) return;
	fl=1;
}
void rot1(){
	u1=u2+u3-u1;
	v1=v2+v3-v1;
}
void rot2(){
	u2=u1+u3-u2;
	v2=v1+v3-v2;
}
void rot3(){
	u3=u1+u2-u3;
	v3=v1+v2-v3;
}
mt19937 rnd(time(0));
int r;
void solve(){
	scanf("%lld%lld%lld%lld%lld%lld",&x1,&y1,&x2,&y2,&x3,&y3);
	scanf("%lld%lld%lld%lld%lld%lld",&u1,&v1,&u2,&v2,&u3,&v3);
//	for(int i=1;i<=100;i++){
//		r=rnd()%3;
//		if(r==0) rot1();
//		if(r==1) rot2();
//		if(r==2) rot3();
//	}
//	cerr<<u1<<' '<<v1<<' '<<u2<<' '<<v2<<' '<<u3<<' '<<v3<<'\n'; 
	fl=0;
	x2-=x1,y2-=y1;
	x3-=x1,y3-=y1;
	upd(); 
	rot1(),upd();
	rot2(),upd();
	rot3(),upd();
	rot1(),upd();
	rot2(),upd();
	rot3(),upd();
	rot3(),rot2(),rot1();
	rot3(),rot2(),rot1();
	rot2(),rot3();
	rot3(),upd();
	rot1(),upd();
	rot2(),upd();
	rot3(),upd();
	rot1(),upd();
	rot2(),upd();
	rot2(),rot1(),rot3();
	rot2(),rot1(),rot3();
	rot1(),rot2();
	rot2(),upd();
	rot3(),upd();
	rot1(),upd();
	rot2(),upd();
	rot3(),upd();
	rot1(),upd();
	printf(fl?"Yes\n":"No\n");
}
int main(){
	scanf("%d",&T);
	while(T--) solve();
	return 0;
} 