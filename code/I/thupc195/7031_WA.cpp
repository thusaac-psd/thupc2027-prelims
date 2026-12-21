#include<bits/stdc++.h>
#define int long long
using namespace std;
int t;
int a1,b1,a2,b2,a3,b3;
int c1,d1,c2,d2,c3,d3;

int dis(int a,int b,int c,int d){
	return (a-c)*(a-c)+(b-d)*(b-d);
}

signed main(){
	cin>>t;
	while(t--){
		int ok=1;
		cin>>a1>>b1>>a2>>b2>>a3>>b3;
		cin>>c1>>d1>>c2>>d2>>c3>>d3;
		if(dis(a1,b1,a2,b2)!=dis(c1,d1,c2,d2))ok=0;
		if(dis(a1,b1,a3,b3)!=dis(c1,d1,c3,d3))ok=0;
		if(dis(a3,b3,a2,b2)!=dis(c3,d3,c2,d2))ok=0;
		int n1=a2+a3-a1,m1=b2+b3-b1;
		int dx1=(n1-a1),dy1=(m1-b1);
		int a4=2*a3-a1,b4=2*b3-b1;
		int n2=a3+a4-n1,m2=b3+b4-m1;
		int dx2=(n2-n1),dy2=(m2-m1);
		int aa1=c1-a1,bb1=d1-b1,aa2=c2-a2,bb2=d2-b2,aa3=c3-a3,bb3=d3-b3;
		if((dy1*aa1-dx1*bb1)%(dy1*dx2-dx1*dy2)!=0)ok=0;
		if((dy1*aa2-dx1*bb2)%(dy1*dx2-dx1*dy2)!=0)ok=0;
		if((dy1*aa3-dx1*bb3)%(dy1*dx2-dx1*dy2)!=0)ok=0; 
		int q1=(dy1*aa1-dx1*bb1)/(dy1*dx2-dx1*dy2);
		if((aa1-q1*dx2)%dx1!=0)ok=0;
		int q2=(dy1*aa2-dx1*bb2)/(dy1*dx2-dx1*dy2);
		if((aa2-q2*dx2)%dx1!=0)ok=0;
		int q3=(dy1*aa3-dx1*bb3)/(dy1*dx2-dx1*dy2);
		if((aa3-q3*dx2)%dx1!=0)ok=0;
		if(q1!=q2 || q2!=q3)ok=0;
		if(ok==1)cout<<"Yes";
		else cout<<"No";
		printf("\n");
	}
}