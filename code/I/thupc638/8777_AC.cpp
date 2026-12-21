#include<iostream>
#define int long long
using namespace std;
int t;
int x1,y1,x2,y2,x3,y3;
int u1,v1,u2,v2,u3,v3;
bool check2(int x1,int y1,int x2,int y2){
	return x1*y2==x2*y1&&x1*x2+y1*y2>=0;
}
int dis(int x1,int y1,int x2,int y2){
	return (x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
}
bool check(int x1,int y1,int x2,int y2,int x3,int y3,int id){
	int m=x2-x1,n=y2-y1;
	int r=x3-x2,s=y3-y2;
	int c=u1-x1,d=v1-y1;
	if(r*n!=s*m){
		if((c*s-d*r)%(m*s-n*r)!=0) return false;
		if((c*n-d*m)%(r*n-s*m)!=0) return false;
		int k1=(c*n-d*m)/(r*n-s*m);
		int k2=(c*s-d*r)/(m*s-n*r);
		if((k1+k2+id)%3!=0) return false;
	}
	if(dis(x1,y1,x2,y2)!=dis(u1,v1,u2,v2)) return false;
	if(dis(x1,y1,x3,y3)!=dis(u1,v1,u3,v3)) return false;
	if(dis(x2,y2,x3,y3)!=dis(u2,v2,u3,v3)) return false;
	return check2(m,n,u2-u1,v2-v1)&&
	       check2(x3-x1,y3-y1,u3-u1,v3-v1)&&
	       check2(r,s,u3-u2,v3-v2);
}
bool check3(int x1,int y1,int x2,int y2,int x3,int y3){
	return check(x1,y1,x2,y2,x3,y3,0)||
	       check(x2,y2,x3,y3,x1,y1,1)||
	       check(x3,y3,x1,y1,x2,y2,2);
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>t;
	while(t--){
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		cin>>u1>>v1>>u2>>v2>>u3>>v3;
		if(check3(x1,y1,x2,y2,x3,y3)||
		   check3(x1,y1,x2,y2,x1+x2-x3,y1+y2-y3)) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}
