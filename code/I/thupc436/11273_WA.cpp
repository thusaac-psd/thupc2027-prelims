#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int _;

char *p1,*p2,buf[100000];
#define nc()(p1==p2&&(p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)

ll rd(){
	ll f=1,x=0;
	char ch=nc();
	while(ch<'0'||ch>'9'){
		if(ch=='-'){
			f=-1;
		}
		ch=nc();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=nc();
	}
	return x*f;
}

int main() {
	_=rd();
	while(_--){
		ll x1=rd(),y1=rd(),x2=rd(),y2=rd(),x3=rd(),y3=rd(),xx1=rd(),yy1=rd(),xx2=rd(),yy2=rd(),xx3=rd(),yy3=rd();
		ll ux=x2-x1,uy=y2-y1,vx=x3-x1,vy=y3-y1,uux=xx2-xx1,uuy=yy2-yy1,vvx=xx3-xx1,vvy=yy3-yy1;
		bool flag1=0,flag2=0;
		if(uux==ux&&uuy==uy&&vvx==vx&&vvy==vy){
			flag1=1;
		}
		if(uux==-vx&&uuy==-vy&&vvx==-ux&&vvy==-uy){
			flag1=1;
		}
		if(uux==vx-ux&&uuy==vy-uy&&vvx==vx&&vvy==vy){
			flag1=1;
		}
		if(uux==ux&&uuy==uy&&vvx==ux-vx&&vvy==uy-vy){
			flag1=1;
		}
		if(uux==-vx&&uuy==-vy&&vvx==ux-vx&&vvy==uy-vy){
			flag1=1;
		}
		if(uux==-vx&&uuy==-vy&&vvx==ux-vx&&vvy==uy-vy){
			flag1=1;
		}
		if(uux==vx-ux&&uuy==vy-ux&&vvx==-ux&&vvy==-uy){
			flag1=1;
		}
		ll m=vx*uy-vy*ux,sa=(xx1-x1)*vy-(yy1-y1)*vx,sb=(xx1-x1)*uy-(yy1-y1)*ux;
		if(m!=0&&sa%(-m)==0&&sb%m==0){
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