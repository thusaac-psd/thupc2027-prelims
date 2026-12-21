#include<array>
#include<iostream>
using namespace std;
using ll=long long;
struct point{ll x,y;};
point operator-(point a,point b){return{a.x-b.x,a.y-b.y};}
ll cross(point a,point b){return a.x*b.y-a.y*b.x;}
bool unit(point v){
	return((v.x==1||v.x==-1)&&(v.y==0||v.y==-v.x))
		||(v.x==0&&(v.y==1||v.y==-1));
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin>>t;
	while(t--){
		array<point,3>p,q;
		for(auto&z:p)cin>>z.x>>z.y;
		for(auto&z:q)cin>>z.x>>z.y;
		point u=p[1]-p[0],v=p[2]-p[0];
		ll det=cross(u,v);
		bool ok=true;
		for(int i=0;i<3;++i){
			point b=q[i]-p[0];
			ll x=cross(b,v),y=cross(u,b);
			if(x%det||y%det){ok=false;break;}
			q[i]={x/det,y/det};
			if((q[i].x%3-q[i].y%3-(i==1)+(i==2))%3)ok=false;
		}
		if(ok)for(int i=0;i<3;++i){
			if(!unit(q[i]-q[(i+1)%3]))ok=false;
		}
		cout<<(ok?"Yes\n":"No\n");
	}
}