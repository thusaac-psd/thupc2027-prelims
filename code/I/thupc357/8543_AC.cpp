#include<bits/stdc++.h>
#define ll long long
#define double long double
using namespace std;
double eps=1e-18;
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
	__int128 det=(__int128)v[0].x*v[1].y-(__int128)v[1].x*v[0].y;
	__int128 x=(__int128)dx*v[1].y-(__int128)v[1].x*dy;
	__int128 y=(__int128)v[0].x*dy-(__int128)dx*v[0].y;
	if(x%det==0&&y%det==0)
		puts("Yes");
	else	puts("No");
}
int main(){
	// #ifdef alarm5854
	// freopen("in.in","r",stdin);
	// freopen("out.out","w",stdout);
	// #endif
	scanf("%lld",&T);
	while(T--){
		solve();
	}
	return 0;
}