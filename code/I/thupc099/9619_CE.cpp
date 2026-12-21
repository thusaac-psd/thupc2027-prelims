#include<bits/stdc++.h>
using namespace std;
#define int long long
int x4,y4,x5,y5,x6,y6;
int x1,y1,x2,y2,x3,y3;
int u1,v1,u2,v2,u3,v3;
bool check(int q,int w){
	int A=q,B=x1-x2,C=x1-x3,D=w,E=y1-y2,F=y1-y3;
	double x,y;
	if(B!=0 && C!=0){
		y=(D-A*E/B)/(F*B-C*E);
		x=(A-C*y)/B;
	}
	else if(B==0){
		y=A/C;
		x=(D-F*y)/E;
	}
	else if(C==0){
		x=A/B;
		y=(D-E*x)/F;
	}
	else if(E==0){
		y=D/F;
		x=(A-C*y)/B;
	}
	else if(F==0){
		x=D/E;
		y=(A-B*x)/C;
	}	
	int xx=x,yy=y;
	
	if(xx!=x || yy!=y){
		return false;
	}
	xx=(xx%3+3)%3;
	yy=(yy%3+3)%3;
	if((xx==0 && yy==0) || (xx==1 && yy==2) || (xx==2 || yy==1)){
		return true;
	}
	else{
		return false;
	}
}
signed main(){
	
	int T;
	cin>>T;
	while(T--){
		cin>>x4>>y4>>x5>>y5>>x6>>y6;
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		
		if(!(x1-y1==x4-y4 && x2-y2==x5-y5 && x3-y3==x6-y6)){
			cout<<"No\n";
			continue;
		}
		int u1=x4,v1=y4,u2=x5,v2=y5,u3=x6,v3=y6;
		if(check(u1-x1,v1-y1) && check(u2-x2,v2-y2) && check(u3-x3,v3-y3)){
			cout<<"Yes\n";
			continue;
		}
		else {
			cout<<"No\n";
			continue;
		}
		
	}
	return 0;
} 