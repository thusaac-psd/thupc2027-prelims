#include<algorithm>
#include<iostream>
#include<cmath>
using namespace std;
double dist(int x,int y,int X,int Y){
	return sqrt((x-X)*(x-X)+(Y-y)*(Y-y));
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		int x[4]{},y[4]{},X[4]{},Y[4]{};
		double d1[4]{},d2[4]{};
		for(int i=1;i<=3;i++) cin>>x[i]>>y[i];
		d1[1]=dist(x[1],y[1],x[2],y[2]);
		d1[2]=dist(x[1],y[1],x[3],y[3]);
		d1[3]=dist(x[3],y[3],x[2],y[2]);
		for(int i=1;i<=3;i++) cin>>X[i]>>Y[i];
		d2[1]=dist(X[1],Y[1],X[2],Y[2]);
		d2[2]=dist(X[1],Y[1],X[3],Y[3]);
		d2[3]=dist(X[3],Y[3],X[2],Y[2]);
		int ans=1;
		for(int i=1;i<=3;i++) {
			if(d1[i]!=d2[i])ans=0;
		}
		double k1=(1.0*y[1]-y[2])/(1.0*x[1]-x[2]),
		k2=(1.0*y[2]-y[3])/(1.0*x[2]-x[3]),
		k3=(1.0*y[1]-y[3])/(1.0*x[1]-x[3])
		,K1=(1.0*Y[1]-Y[2])/(1.0*X[1]-X[2])
		,K2=(1.0*Y[2]-Y[3])/(1.0*X[2]-X[3])
		,K3=(1.0*Y[1]-Y[3])/(1.0*X[1]-X[3]);
		double b1=y[1]-k1*x[1]
		,b2=y[2]-k1*x[2]
		,b3=y[1]-k1*x[1]
		,B1=Y[1]-k1*X[1]
		,B2=Y[2]-k1*X[2]
		,B3=Y[1]-k1*X[1];
		ans&=(1.0*y[1]-y[2])/(1.0*x[1]-x[2])==(1.0*Y[1]-Y[2])/(1.0*X[1]-X[2]);
		ans&=(1.0*y[2]-y[3])/(1.0*x[2]-x[3])==(1.0*Y[2]-Y[3])/(1.0*X[2]-X[3]);
		ans&=(1.0*y[1]-y[3])/(1.0*x[1]-x[3])==(1.0*Y[1]-Y[3])/(1.0*X[1]-X[3]);
		double l1=fabs(k1*x[3]-y[3]+b1)/sqrt(k1*k1+1)
		,l2=fabs(k2*x[1]-y[1]+b2)/sqrt(k2*k2+1)
		,l3=fabs(k3*x[2]-y[2]+b3)/sqrt(k3*k3+1),
		L1=fabs(K1*X[3]-Y[3]+B1)/sqrt(K1*K1+1),
		L2=fabs(K2*X[1]-Y[1]+B2)/sqrt(K2*K2+1),
		L3=fabs(K3*X[2]-Y[2]+B3)/sqrt(K3*K3+1);
		if(!ans) cout<<"NO\n";
		else cout<<"YES\n";

		
	}
   
	return 0;
}