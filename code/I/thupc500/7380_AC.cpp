#include<iostream>
#include<algorithm>
using namespace std;
int T;
#define ll __int128
struct tra2{//(x1,y1)is startpoint
	ll x1,y1,A,B,C,D;
	//A=x2-x1,B=x3-x1,C=y2-y1,D=y3-y1;
	//x1+k1A+k2B==x,y1+k1C+k2D==y;
	//if tra_a(x1,y1) could transform to tra_b(x,y):(Cx1-Cx+Ay-Ay1)%(AD-BC)==0,
	//k2=(Cx1-Cx+Ay-Ay1)/(AD-BC),(y-x+x1-y1-k2(D-B))%(C-A)==0;
	bool check(tra2 a){
//		if(a.A!=A||a.B!=B||a.C!=C||a.D!=D) swap(a.A,a.B),swap(a.C,a.D);
		if(a.A!=A||a.B!=B||a.C!=C||a.D!=D) return 0;
		ll x=a.x1,y=a.y1;
		if((C*x1-C*x+A*y-A*y1)%(A*D-B*C)!=0) return 0;
		ll k2=(C*x1-C*x+A*y-A*y1)/(A*D-B*C);
		if(C==A) return 0;
		if((y-x+x1-y1-k2*(D-B))%(C-A)!=0) return 0;
		ll k1=(y-x+x1-y1-k2*(D-B))/(C-A);
		if((k1%3+3)%3==(k2%3+3)%3) return 1;
		return 0;
	}
};
struct tra{
	long long x1,y1,x2,y2,x3,y3;
	void sort(){
//		if(x1>x2) swap(x1,x2),swap(y1,y2);
//		if(x2>x3) swap(x2,x3),swap(y2,y3);
//		if(x1>x2) swap(x1,x2),swap(y1,y2);
//		if(x1==x2&&y1>y2) swap(x1,x2),swap(y1,y2);
	}
	tra2 trans(){
		sort();
		return tra2{(ll)x1,(ll)y1,(ll)x2-x1,(ll)x3-x1,(ll)y2-y1,(ll)y3-y1};
	}
	void rig(){
		tra tmp={x2+x3-x1,y2+y3-y1,2*x3-x1,2*y3-y1,x3,y3};
		x1=tmp.x1,y1=tmp.y1;x2=tmp.x2,y2=tmp.y2;x3=tmp.x3,y3=tmp.y3;
	}
};
int main() {
    // Your code here
    scanf("%d",&T);
    while(T--){
    	tra s1,s2,s3,s4,s5,s6,end;
    	long long x1,y1,x2,y2,x3,y3;
    	tra2 startv,endv;
    	scanf("%lld%lld%lld%lld%lld%lld",&x1,&y1,&x2,&y2,&x3,&y3);
    	scanf("%lld%lld%lld%lld%lld%lld",&end.x1,&end.y1,&end.x2,&end.y2,&end.x3,&end.y3);
    	if((end.x2-end.x1)==(end.y2-end.y1)) swap(end.x2,end.x3),swap(end.y2,end.y3),swap(x2,x3),swap(y2,y3);
    	s1={x1,y1,x2,y2,x3,y3};
    	s2={x1,y1,x2,y2,x1+x2-x3,y1+y2-y3};
    	s3={x1,y1,x1+x3-x2,y1+y3-y2,x3,y3};
    	s4={x3+x2-x1,y3+y2-y1,x2,y2,x3,y3};
    	s5={x1,y1,2*x1-x3,2*y1-y3,x1+x2-x3,y1+y2-y3};
    	s6={x1,y1,x1+x3-x2,y1+y3-y2,2*x1-x2,2*y1-y2};
    	endv=end.trans();
    	startv=s1.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	startv=s2.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	startv=s3.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	startv=s4.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	startv=s5.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	startv=s6.trans();
    	if(endv.check(startv)){
    		puts("Yes");
    		goto next;
		}
    	puts("No");
    	next:;
	}
    return 0;
}
