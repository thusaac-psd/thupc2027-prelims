#include<bits/stdc++.h>
using namespace std;
#define int long long
int xz4,yz4,xz5,yz5,xz6,yz6;
int xz1,yz1,xz2,yz2,xz3,yz3;
int u1,v1,u2,v2,u3,v3;
bool check(int q,int w){
	int A=q,B=xz1-xz2,C=xz1-xz3,D=w,E=yz1-yz2,F=yz1-yz3;
	double x=0,y=0;
	//if((B==0 && E==0) || (C==0 && F==0) ||(C==0 && B==0) || (E==0 && F==0))return false;
	if(B==0){
		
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
	else{
		//if((F*B-C*E)==0)return false;
		y=(D-A*E/B)/(F*B-C*E)*B;
		x=(A-C*y)/B;
	}
	int xx=x,yy=y;
	
	if(xx!=x || yy!=y){
		return false;
	}
	xx=(xx%3+3)%3;
	yy=(yy%3+3)%3;
	
	if((xx==0 && yy==0) || (xx==1 && yy==2) || (xx==2 && yy==1)){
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
		cin>>xz1>>yz1>>xz2>>yz2>>xz3>>yz3;
		cin>>xz4>>yz4>>xz5>>yz5>>xz6>>yz6;
		
		
		if(!(xz1-yz1==xz4-yz4 && xz2-yz2==xz5-yz5 && xz3-yz3==xz6-yz6)){
			cout<<"No\n";
			continue;
		}
		if((xz1==xz2 && yz1==yz2) || (xz1==xz3 && yz1==yz3) ||(xz2==xz3 && yz2==yz3)||(xz4==xz5 && yz4==yz5) || (xz4==xz6 && yz4==yz6) ||(xz5==xz6 && yz5==yz6)){
			cout<<"No\n";
			continue;
		}
		int u1=xz4,v1=yz4,u2=xz5,v2=yz5,u3=xz6,v3=yz6;
		if(check(u1-xz1,v1-yz1) && check(u2-xz2,v2-yz2) && check(u3-xz3,v3-yz3)){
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