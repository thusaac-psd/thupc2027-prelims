#include<bits/stdc++.h>
using namespace std;
using LL=long long;
struct Point{
	LL x,y;
	bool operator==(Point p){
		return x==p.x&&y==p.y;
	}
};
struct Triangle{
	Point p[3];
	bool operator==(Triangle t){
		return p[0]==t.p[0]&&p[1]==t.p[1]&&p[2]==t.p[2];
	}
};
Triangle flip(Triangle t,int idx){
	assert(idx>=0&&idx<3);
	t.p[idx].x=t.p[0].x+t.p[1].x+t.p[2].x-t.p[idx].x*2;
	t.p[idx].y=t.p[0].y+t.p[1].y+t.p[2].y-t.p[idx].y*2;
	return t;
}
Triangle A,B;
Triangle tmp[6];
bool chk(Triangle t1,Triangle t2){
	LL dx=t2.p[0].x-t1.p[0].x,dy=t2.p[0].y-t1.p[0].y;
	Triangle t=t1;
	for(int i=0;i<3;i++)t.p[i].x=t1.p[i].x+dx,t.p[i].y=t1.p[i].y+dy;
	if(!(t==t2))return false;
	LL dx1=tmp[2].p[0].x-tmp[0].p[0].x,dy1=tmp[2].p[0].y-tmp[0].p[0].y;
	LL dx2=tmp[4].p[0].x-tmp[0].p[0].x,dy2=tmp[4].p[0].y-tmp[0].p[0].y;
	// cout<<dx1<<","<<dy1<<" "<<dx2<<","<<dy2<<"\n";
	// cout<<dx<<","<<dy<<"\n";
	LL k1=dx2*dy1-dx1*dy2,b1=dx*dy1-dy*dx1;
	if((k1==0&&b1!=0)||b1%k1)return false;
	LL b=b1/k1;
	LL k2=dx1,b2=dx-b*dx2;
	if(k2==0&&b2==0){
		k2=dy1,b2=dy-b*dy2;
	}
	if((k2==0&&b2!=0)||b2%k2)return false;
	LL a=b2/k2;
	assert(dx==dx1*a+b*dx2&&dy==a*dy1+b*dy2);
	// cout<<a<<" "<<b<<"\n";
	return true;
}
void solve(){
	for(int i=0;i<3;i++)cin>>A.p[i].x>>A.p[i].y;
	for(int i=0;i<3;i++)cin>>B.p[i].x>>B.p[i].y;
	tmp[0]=A;
	for(int i=1,flag=0;i<6;i++,flag^=1)
		tmp[i]=flip(tmp[i-1],flag);
	for(int i=0;i<6;i++)
		if(chk(tmp[i],B)){
			// cout<<i<<"\n";
			cout<<"YES\n";
			return;
		}
	cout<<"NO\n";
}
int main(){
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int T;
	cin>>T;
	while(T--)solve();
	return 0;
}