#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define int long long

using namespace std;
const int N=2e5+5;
const int inf=2e9;
struct point{
	int x,y;
}a[4],b[4],c[4];
point operator-(const point&a, const point&b){
    return {a.x-b.x,a.y-b.y};
}
bool check(int u,int v,int p,int q){
	return a[u].x-a[v].x==b[p].x-b[q].x&&a[u].y-a[v].y==b[p].y-b[q].y;
}
int cross(point a,point b){
	return a.x*b.y-a.y*b.x;
}
point jiaodian(point a,point b,point c,point d){
	point r=b-a,s=d-c,w=c-a;
	int den=cross(r,s),T=cross(w,s);
	double t=T/den;
	int x=a.x+t*r.x,y=a.y+t*r.y;
	return {x,y};
}
int t1=-inf,t2=-inf;
bool check2(point a,point b,point c,point d){
	int dx=(a.x-b.x),dy=(a.y-b.y);
	int sx=c.x-d.x,sy=c.y-d.y;
	if(dx==0){
		if(sx!=0)return false;
		if(sy%dy==0){
			if(t1==-inf)t1=sy/dy;
			else t2=sy/dy;
			return true;
		}
		else return false;
	}
	//cout<<'a';
	if(dy==0){
		if(sy!=0)return false;
		if(sx%dx==0){
			if(t1==-inf)t1=sx/dx;
			else t2=sx/dx;
			return true;
		}
		else return false;
	}
	//cout<<'b';
	if(sx%dx==0&&sy%dy==0&&sx/dx==sy/dy){
		if(t1==-inf)t1=sy/dy;
		else t2=sy/dy;
		return true;
	}
	else return false;
}
void solve(){
	t1=-inf,t2=-inf;
	rep(i,1,3)cin>>a[i].x>>a[i].y;
	rep(i,1,3)cin>>b[i].x>>b[i].y;
	int i=1,j=2,k=3,sum=0;
	while(!(check(1,2,1,2)&&check(1,3,1,3)&&check(2,3,2,3))){
		if(sum>=12){
			cout<<"No\n";
			return;
		}
		a[k].x=a[i].x+a[j].x-a[k].x;
		a[k].y=a[i].y+a[j].y-a[k].y;
		k--;i--;j--;
		if(k==0)k=3;
		if(i==0)i=3;
		if(j==0)j=3;
		sum++;
	}
	//return;
	point p=jiaodian(a[1],a[2],b[1],b[3]);
	//cout<<p.x<<' '<<p.y<<endl;
	if(check2(a[1],a[2],a[1],p)&&check2(a[1],a[3],p,b[1])){
		//cout<<t1<<' '<<t2<<endl;
		if((t1-t2)%3==0)
			cout<<"Yes\n";
		else cout<<"No\n";
	}
	else cout<<"No\n";
	/*if(check2(a[1],a[2],a[1],p))
	int dx=(a[1].x-a[2].x)*3,dy=(a[1].y-a[2].y)*3;
	int sx=a[1].x-p.x,sy=a[1].y-p.y;
	if(sx%dx==0&&sy%dy==0&&sx/dx==sy/dy);
	else {
		cout<<"No\n";
		return;
	}
	dx=(a[1].x-a[3].x)*3,(dy=a[1].y-a[3].y)*3;
	sx=b[1].x-p.x,sy=b[1].y-p.y;
	if(sx%dx==0&&sy%dy==0&&sx/dx==sy/dy);
	else {
		cout<<"No\n";
		return;
	}
	cout<<"Yes"<<endl;*/
}
signed main(){
	std::cin.tie(nullptr);std::cout.tie(nullptr);
	ios::sync_with_stdio(false);
	int TEST=1;
	cin>>TEST;
	while(TEST--)
		solve();
	return 0;
}