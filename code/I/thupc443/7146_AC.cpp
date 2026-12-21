#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define il inline 
#define pb push_back
#define sz(x) (int((x).size()))
using namespace std;
using ll=long long;
struct vec {
	ll x,y;
} a[3],b[3];
il vec operator+(const vec &a,const vec &b) {
	return {a.x+b.x,a.y+b.y};
}
il vec operator-(const vec &a,const vec &b) {
	return {a.x-b.x,a.y-b.y};
}
il bool operator==(const vec &a,const vec &b) {
	return a.x==b.x&&a.y==b.y;
}
il bool operator!=(const vec &a,const vec &b) {
	return a.x!=b.x||a.y!=b.y;
}
il vec operator*(ll a,const vec &b) {
	return {a*b.x,a*b.y};
}
vec calc(vec x,vec y,vec k) {
	ll a=x.x,b=y.x,c=k.x;
	ll n=x.y,m=y.y,t=k.y;
	return {(b*t-m*c)/(b*n-a*m),(a*t-n*c)/(a*m-n*b)};
}
bool check() {
	fu(i,0,3) {
		int p[3];
		p[0]=i,p[1]=(i+1)%3,p[2]=(i+2)%3;
		bool ok=1;
		fu(i,0,3) if(b[p[i]]-a[i]!=b[p[0]]-a[0]) ok=0;
		if(!ok) continue;
		vec k=b[p[0]]-a[0];
		vec x=a[1]-a[0],y=a[2]-a[0];
		vec t=calc(x,y,k);
		if(t.x*x+t.y*y!=k) continue;
		if(p[0]==((t.x-t.y)%3+3)%3&&(p[1]==(p[0]+1)%3&&p[2]==(p[0]+2)%3)) {
			cout<<"Yes\n";
			return 1;
		}
	}
	return 0;
}
void solve() {
	fu(i,0,3) cin>>a[i].x>>a[i].y;
	fu(i,0,3) cin>>b[i].x>>b[i].y;
	if(check()) return ;
	a[0].x=a[1].x+a[2].x-a[0].x;
	a[0].y=a[1].y+a[2].y-a[0].y;
	if(check()) return ;
	cout<<"No\n";
}
void clear() {

}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	int Tc;
	cin>>Tc;
	while(Tc--) solve(),clear();
	return 0;
}