#include<iostream>
using std::cin,std::cout;
long long x1,y1,x2,y2,x3,y3;
long long u1,v1,u2,v2,u3,v3;
void solve(){
	cin>>x1>>y1>>x2>>y2>>x3>>y3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	long long d=(x2-x1)*(y3-y1)-(x3-x1)*(y2-y1);
	long long dx1,dy1,dx2,dy2,dx3,dy3;
	dx1=(u1-x1)*(y3-y1)-(v1-y1)*(x3-x1);
	dy1=-(u1-x1)*(y2-y1)+(v1-y1)*(x2-x1);
	dx2=(u2-x1)*(y3-y1)-(v2-y1)*(x3-x1);
	dy2=-(u2-x1)*(y2-y1)+(v2-y1)*(x2-x1);
	dx3=(u3-x1)*(y3-y1)-(v3-y1)*(x3-x1);
	dy3=-(u3-x1)*(y2-y1)+(v3-y1)*(x2-x1);
	if(dx1%d||dx2%d||dx3%d||dy1%d||dy2%d||dy3%d){
		cout<<"No\n";
		return;
	}
	dx1/=d,dy1/=d,dx2/=d,dy2/=d,dx3/=d,dy3/=d;
	int p1=((dx1-dy1)%3+3)%3+1;
	int p2=((dx2-dy2)%3+3)%3+1;
	int p3=((dx3-dy3)%3+3)%3+1;
	if(p1!=1||p2!=2||p3!=3){
		cout<<"No\n";
		return;
	}
	if(dx2==dx1+1&&dy2==dy1&&dx3==dx1&&dy3==dy1+1) cout<<"Yes\n";
	else if(dx2==dx1&&dy2==dy1-1&&dx3==dx1-1&&dy3==dy1) cout<<"Yes\n";
	else if(dx3==dx2+1&&dy3==dy2&&dx1==dx2&&dy1==dy2+1) cout<<"Yes\n";
	else if(dx3==dx2&&dy3==dy2-1&&dx1==dx2-1&&dy1==dy2) cout<<"Yes\n";
	else if(dx1==dx3+1&&dy1==dy3&&dx2==dx3&&dy2==dy3+1) cout<<"Yes\n";
	else if(dx1==dx3&&dy1==dy3-1&&dx2==dx3-1&&dy2==dy3) cout<<"Yes\n";
	else cout<<"No\n";
}
int main(){
	cin.tie(nullptr)->sync_with_stdio(false);
	int T=1;
	cin>>T;
	while(T--) solve();
	return 0;
}