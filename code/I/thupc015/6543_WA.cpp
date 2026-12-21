#include <bits/stdc++.h>
#define int long long
using namespace std;
int t;
struct point{
	int x,y,i;
	bool operator < (const point &k)const{
		if(y*k.x==k.y*x){
			if(x==k.x) return y>k.y;
			return x<k.x;
		}
		return y*k.x>k.y*x;
	}
};
int dis(point x,point y){
	return (x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y);
}
struct tri{
	point p[3];
	void init(){
		for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y,p[i].i=i,p[i].x+=1e9+1,p[i].y+=1e9+1;
		sort(p,p+3);
	}
	bool operator !=(const tri &k)const{
		int lst=dis(p[0],k.p[0]);
		for(int i=0;i<3;i++){
			if(dis(p[i],k.p[i])!=lst) return 1; 
		}
		return 0;
	}
	void ope(){
		p[0].x=p[1].x+p[2].x-p[0].x;
		p[0].y=p[1].y+p[2].y-p[0].y;
		sort(p,p+3);
	}
	void print(){
		for(int i=0;i<3;i++) cout<<p[i].x<<' '<<p[i].y<<' '<<p[i].i<<'\n'; 
	}
}x,y;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		x.init(),y.init();
		if(x!=y){
			x.ope();
			if(x!=y){
				cout<<"No\n";
				continue;
			}
		}
		point a=(point){x.p[0].x-x.p[1].x,x.p[2].x-x.p[0].x,0};
		point b=(point){x.p[0].y-x.p[1].y,x.p[2].y-x.p[0].y,0};
		point c=(point){y.p[0].x-x.p[0].x,y.p[0].y-x.p[0].y,0};
		if(!a.x) swap(b,a);
		int xa=b.x*a.y-b.y*a.x,xb=c.x*b.x-c.y*a.x;
		if(xb%xa){
			cout<<"No\n";
			continue;
		}
		int valy=xb/xa,valx=c.x-a.y*valy;
		if(valx%a.x){
			cout<<"No\n";
			continue; 
		}
		valx/=a.x;
		int k=valx+valy;
//		cout<<a.x<<' '<<a.y<<' '<<b.x<<' '<<b.y<<' '<<c.x<<' '<<c.y<<'\n';
		bool mk=1;
//		cout<<k<<'\n';
//		x.print(),y.print();
		for(int i=0;i<3;i++) mk&=(y.p[((i+k)%3+3)%3].i==x.p[i].i);//,cout<<x.p[((i+k)%3+3)%3].i<<' '<<y.p[i].i<<'\n';
		cout<<(mk?"Yes":"No")<<'\n';
	}
	return 0;
}
