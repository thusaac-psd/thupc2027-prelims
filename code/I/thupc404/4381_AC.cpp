#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
int t;
long long x[6],y[6],u[6],v[6],vecu[3],vecv[3];
bool solve(int i){
	long long ax = x[i+1]-x[i],ay = y[i+1]-y[i];
	long long bx = x[i+2]-x[i],by = y[i+2]-y[i];
	long long dx = u[i]-x[i],dy = v[i]-y[i];
	long long a1 = bx*dy-by*dx,b1 = bx*ay-by*ax;
	long long a2 = ax*dy-ay*dx,b2 = ax*by-ay*bx;
	if(b1<0) a1 = -a1,b1 = -b1;
	if(b2<0) a2 = -a2,b2 = -b2;
	if(a1%b1||a2%b2) return 0;
	a1 /= b1,a2 /= b2;
	a1 = (a1%3+3)%3,a2 = (a2%3+3)%3;
	return a1==a2;
}
int main(){
	scanf("%d",&t);
	while(t--){
		for(int i = 0;i<3;i++) scanf("%lld%lld",&x[i],&y[i]),x[i+3]=x[i],y[i+3]=y[i];
		for(int i = 0;i<3;i++) scanf("%lld%lld",&u[i],&v[i]),u[i+3]=u[i],v[i+3]=v[i];
		bool flag = 1;
		for(int i = 0;i<3;i++) vecu[i] = (x[i+1]-x[i])*(x[i+1]-x[i])+(y[i+1]-y[i])*(y[i+1]-y[i]);
		for(int i = 0;i<3;i++) vecv[i] = (u[i+1]-u[i])*(u[i+1]-u[i])+(v[i+1]-v[i])*(v[i+1]-v[i]);
		sort(vecu,vecu+3),sort(vecv,vecv+3);
		for(int i = 0;i<3;i++) flag &= (vecu[i]==vecv[i]);
		if(solve(0)&&solve(1)&&solve(2)&&flag) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}