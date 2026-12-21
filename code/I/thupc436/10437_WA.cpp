#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int _;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>_;
	while(_--){
		ll x1,y1,x2,y2,x3,y3,xx1,yy1,xx2,yy2,xx3,yy3;
		cin>>x1>>y1>>x2>>y2>>x3>>y3>>xx1>>yy1>>xx2>>yy2>>xx3>>yy3;
		ll ux=x2-x1,uy=y2-y1,vx=x3-x1,vy=y3-y1,uux=xx2-xx1,uuy=yy2-yy1,vvx=xx3-xx1,vvy=yy3-yy1;
		bool flag1=0,flag2=0;
		if((uux==ux&&uuy==uy&&vvx==vx&&vvy==vy)||(uux==-vx&&uuy==-vy&&vvx==-ux&&vvy==-uy)||(uux==vx-ux&&uuy==vy-uy&&vvx==vx&&vvy==vy)||(uux==ux&&uuy==uy&&vvx==ux-vx&&vvy==uy-vy)||(uux==-vx&&uuy==-vy&&vvx==ux-vx&&vvy==uy-vy)||(uux==vx-ux&&uuy==vy-ux&&vvx==-ux&&vvy==-uy)){
			flag1=1;
		}
		ll m=vx*uy-vy*ux,sa=(xx1-x1)*vy-(yy1-y1)*vx,sb=(xx1-x1)*uy-(yy1-y1)*ux;
		if(sa%(-m)==0&&sb%m==0){
			ll a=sa/(-m),b=sb/m;
			if((a-b)%3==0){
				flag2=1;
			}
		}
		if(flag1&&flag2){
			cout<<"Yes\n";
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}
/*
ux*a+vx*b=xx1-x1
uy*a+vy*b=yy1-y1

a%3==b%3
*/