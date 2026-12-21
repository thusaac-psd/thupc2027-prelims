#include<bits/stdc++.h>
#define ll long long
using namespace std;
double eps=1e-12;
ll T;
struct point{
	ll x,y;
	point(ll x=0,ll y=0):x(x),y(y){}
	void init(){
		scanf("%lld%lld",&x,&y);
	}
	friend bool operator <(point a,point b){
		if(a.x^b.x)
			return a.x<b.x;
		return a.y<b.y;
	}
	friend point operator +(point a,point b){
		return point(a.x+b.x,a.y+b.y);
	}
	friend point operator -(point a,point b){
		return point(a.x-b.x,a.y-b.y);
	}
	friend point operator *(ll k,point a){
		return point(k*a.x,k*a.y);
	}
};
bool isint(double x){
	ll k=floor(x+.5);
	return abs(x-k)<eps;
}
bool cmp(point* a,point* b){
	for(ll i=0;i<3;++i){
		if(a[i]<b[i]||b[i]<a[i])
			return 0;
	}
	return 1;
}
void solve(){
	point a[3],b[3],c[3],d[3];
	for(ll i=0;i<3;++i)
		a[i].init();
	for(ll i=0;i<3;++i)
		b[i].init();
	for(ll i=0;i<3;++i)
		c[i]=a[i]-a[(i+2)%3];
	for(ll i=0;i<3;++i)
		d[i]=b[i]-b[(i+2)%3];
	sort(c,c+3);
	sort(d,d+3);
	if(!cmp(c,d)){
		puts("No");
		return;
	}
	for(ll i=0;i<3;++i)
		c[i]=a[i]-a[(i+2)%3];
	for(ll i=0;i<3;++i)
		d[i]=b[i]-b[(i+2)%3];
	while(!cmp(c,d)){
		ll p=rand()%3;
		a[p]=a[(p+1)%3]+a[(p+2)%3]-a[p];
		for(ll i=0;i<3;++i)
			c[i]=a[i]-a[(i+2)%3];
	}
	ll dx=b[0].x-a[0].x,dy=b[0].y-a[0].y;
	for(ll i=1;i<3;++i){
		if(dx!=b[i].x-a[i].x||dy!=b[i].y-a[i].y){
			puts("No");
			return;
		}
	}
	point v[3];
	for(ll i=0;i<3;++i)
		v[i]=a[(i+1)%3]+a[(i+2)%3]-2*a[i];
	if(!v[0].x&&!v[0].y){
		if(!v[1].x&&!v[1].y)
			swap(v[0],v[2]);
		else
			swap(v[0],v[1]);
	}
	if(!v[0].x&&!v[0].y){
		if(dx||dy)
			puts("No");
		else
			puts("Yes");
		return;
	}
	if(v[0].x*v[1].y==v[1].x*v[0].y){
		if(v[0].x*v[2].y==v[2].x*v[0].y){
			if((v[0].x&&dx%v[0].x)||(v[0].y&&dy%v[0].y)||dx*v[0].y!=dy*v[0].x){
				puts("No");
				return;
			}
		}
		swap(v[1],v[2]);
	}
	if(!v[0].x)
		swap(v[0],v[1]);
	double cb1=1.0*v[1].x/v[0].x,cd1=1.0*dx/v[0].x;
	double cb2=v[1].y-cb1*v[0].y,cd2=dy-cd1*v[0].y;
	if(abs(cb2)<eps){
		if(abs(cd2)>eps){
			puts("No");
		}
		else{
			if(isint(cd1))
				puts("Yes");
			else
				puts("No");
		}
		return;
	}
	double y=cd2/cb2;
	double x=cd1-cb1*y;
	if(isint(x)&&isint(y))
		puts("Yes");
	else
		puts("No");
}
int main(){
	#ifdef alarm5854
	freopen("I.in","r",stdin);
	freopen("I.out","w",stdout);
	#endif
	scanf("%lld",&T);
	while(T--){
		solve();
	}
	return 0;
}