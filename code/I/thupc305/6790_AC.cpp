#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll x[4],y[4],u[4],v[4];
ll sx[6],sy[6],tx[6],ty[6];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--){
		for(int i=1;i<=3;i++){
			cin>>x[i]>>y[i];
		}
		for(int i=1;i<=3;i++){
			cin>>u[i]>>v[i];
		}
		ll ax=x[2]-x[1],ay=y[2]-y[1];
		ll bx=x[3]-x[1],by=y[3]-y[1];
		ll ex=u[2]-u[1],ey=v[2]-v[1];
		ll fx=u[3]-u[1],fy=v[3]-v[1];
		sx[0]=ax;sy[0]=ay;tx[0]=bx;ty[0]=by;
		sx[1]=bx-ax;sy[1]=by-ay;tx[1]=bx;ty[1]=by;
		sx[2]=ax;sy[2]=ay;tx[2]=ax-bx;ty[2]=ay-by;
		sx[3]=bx-ax;sy[3]=by-ay;tx[3]=-ax;ty[3]=-ay;
		sx[4]=-bx;sy[4]=-by;tx[4]=ax-bx;ty[4]=ay-by;
		sx[5]=-bx;sy[5]=-by;tx[5]=-ax;ty[5]=-ay;
		int ok=0;
		for(int i=0;i<6;i++){
			if(sx[i]==ex&&sy[i]==ey&&tx[i]==fx&&ty[i]==fy){
				ok=1;
			}
		}
		if(ok){
			ll dx=u[1]-x[1],dy=v[1]-y[1];
			ll d=ax*by-ay*bx;
			ll cu=dx*by-dy*bx;
			ll cv=ax*dy-ay*dx;
			if(cu%d!=0||cv%d!=0){
				ok=0;
			}
			else{
				ll p=cu/d,q=cv/d;
				if(((p%3)-(q%3)+3)%3!=0){
					ok=0;
				}
			}
		}
		if(ok){
			cout<<"Yes\n";
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}