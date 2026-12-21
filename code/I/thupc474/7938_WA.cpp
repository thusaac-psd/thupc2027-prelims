#include <bits/stdc++.h>
using namespace std;
#define int long long
int T;
struct node{
	int x,y;
	node operator-(const node&b){
		return {x-b.x,y-b.y};
	}
	node operator+(const node&b){
		return {x+b.x,y+b.y}; 
	}
	bool operator==(const node&b){
		return x==b.x&&y==b.y;
	}
	bool operator!=(const node&b){
		return x!=b.x||y!=b.y;
	}
}a,b,c,A,B,C,v1,v2;
int gcd(int a,int b){return b==0?a:gcd(b,a%b);}
node operator*(const int&k,const node&x){
	return {k*x.x,k*x.y};
}
void chk(){
	if(!(A-a==B-b&&A-a==C-c)){
		node t=A;
		A=B,B=C,C=t;
		A=A-v1,B=B-v1,C=C-v1;
	}
}
void sol(){
	cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
	cin>>A.x>>A.y>>B.x>>B.y>>C.x>>C.y;
	v1=b-a,v2=c-a;
	chk(),chk(),chk();
	if(A-a!=B-b||A-a!=C-c){
		A={B.x+C.x-A.x,B.y+C.y-A.y};
		chk(),chk(),chk();
	}
	if(A-a!=B-b||A-a!=C-c){
		cout<<"No\n";return;
	}
	node v=A-a;
	double x=1.0*(v.x*v2.y-v.y*v2.x)/(v1.x*v2.y-v1.y*v2.x);
	double y=1.0*(v.x*v1.y-v.y*v1.x)/(v2.x*v1.y-v1.x*v2.y);
	int xx=abs(x)+0.5,yy=abs(y)+0.5;
	if(x<0)xx*=-1;if(y<0)yy*=-1;
	if(xx*v1+yy*v2!=v){
		cout<<"No\n";return;
	}
	if((xx-yy)%3==0)cout<<"Yes\n";
	else cout<<"No\n";
}
signed main(){
	cin>>T;
	while(T--)sol();
	return 0;
}
