#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int T;
int main(){
	scanf("%d",&T);
	while(T--){
		ll x[6],y[6];
		for(int i=0;i<6;++i)scanf("%lld%lld",&x[i],&y[i]);
		ll a=x[1]-x[0],b=y[1]-y[0],c=x[2]-x[1],d=y[2]-y[1],X=x[3]-x[0],Y=y[3]-y[0];
		ll p=a*d-b*c,u=d*X-c*Y,v=a*Y-b*X;
		if(u%p||v%p){
			puts("No");
			continue;
		} 
		u/=p,v/=p;
//		cout<<u<<" "<<v<<endl;
//		cout<<"  "<<x[3]-a-c<<' '<<x[4]<<','<<y[3]-b-d<<' '<<y[4]<<' '<<x[3]-a<<" "<<x[5]<<' '<<y[3]-b<<' '<<y[5]<<endl;
		if((u+v)%3==0&&
			(x[3]+a==x[4]&&y[3]+b==y[4]&&(x[3]-c==x[5]&&y[3]-d==y[5]||x[4]+c==x[5]&&y[4]+d==y[5])
			||x[3]+c==x[4]&&y[3]+d==y[4]&&(x[3]-a==x[5]&&y[3]-b==y[5]||x[4]+a==x[5]&&y[4]+b==y[5])
			||x[3]-a-c==x[4]&&y[3]-b-d==y[4]&&(x[3]-a==x[5]&&y[3]-b==y[5]||x[3]-c==x[5]&&y[3]-d==y[5])))puts("Yes");
		else puts("No");
	}
	return 0;
} 