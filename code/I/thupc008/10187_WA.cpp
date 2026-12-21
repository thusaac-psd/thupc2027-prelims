#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t,x[3],y[3],u[3],v[3],p[3],a[3][3],X;
ll calc(ll x,ll y,ll x1,ll y1){
	return (x1-x)*(x1-x)+(y1-y)*(y1-y);
}
void ni(){
	X=a[1][1]*a[2][2]-a[1][2]*a[2][1];
	swap(a[1][1],a[2][2]);
	a[1][2]=-a[1][2];
	a[2][1]=-a[2][1];
}
bool check(ll x,ll y){
	if(x*a[1][1]%X!=0) return 1;
	if(y*a[1][2]%X!=0) return 1;
	if(x*a[2][1]%X!=0) return 1;
	if(y*a[2][2]%X!=0) return 1;
	return 0;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--){
		cin>>x[0]>>y[0]>>x[1]>>y[1]>>x[2]>>y[2]>>u[0]>>v[0]>>u[1]>>v[1]>>u[2]>>v[2];
		ll lxy[]={calc(x[0],y[0],x[1],y[1]),calc(x[1],y[1],x[2],y[2]),calc(x[0],y[0],x[2],y[2])};
		ll luv[]={calc(u[0],v[0],u[1],v[1]),calc(u[1],v[1],u[2],v[2]),calc(u[0],v[0],u[2],v[2])};
		sort(lxy,lxy+3);
		sort(luv,luv+3);
		if(lxy[0]!=luv[0]||lxy[1]!=luv[1]||lxy[2]!=luv[2]) cout<<"No";
		else{
			x[1]-=x[0];
			y[1]-=y[0];
			x[2]-=x[0];
			y[2]-=y[0];
			u[0]-=x[0];
			v[0]-=y[0];
			u[1]-=x[0];
			v[1]-=y[0];
			u[2]-=x[0];
			v[2]-=y[0];
			a[1][1]=x[1];
			a[1][2]=x[2];
			a[2][1]=y[1];
			a[2][2]=y[2];
			ni();
			if(check(u[0],v[0])||check(u[1],v[1])||check(u[2],v[2])) cout<<"No";
			else{
				ll _u=u[0],_v=v[0];
				u[0]=_u*a[1][1]/X+_v*a[1][2]/X;
				v[0]=_u*a[2][1]/X+_v*a[2][2]/X;
				_u=u[1],_v=v[1];
				u[1]=_u*a[1][1]/X+_v*a[1][2]/X;
				v[1]=_u*a[2][1]/X+_v*a[2][2]/X;
				_u=u[2],_v=v[2];
				u[2]=_u*a[1][1]/X+_v*a[1][2]/X;
				v[2]=_u*a[2][1]/X+_v*a[2][2]/X;
				_u=x[1],_v=y[1];
				x[1]=_u*a[1][1]/X+_v*a[1][2]/X;
				y[1]=_u*a[2][1]/X+_v*a[2][2]/X;
				_u=x[2],_v=y[2];
				x[2]=_u*a[1][1]/X+_v*a[1][2]/X;
				y[2]=_u*a[2][1]/X+_v*a[2][2]/X;
				if((((v[0]-u[0])%3)+3)%3!=0) cout<<"No";
				else if((((v[1]-u[1])%3)+3)%3!=2) cout<<"No";
				else if((((v[2]-u[2])%3)+3)%3!=1) cout<<"No";
				else cout<<"Yes";
			}
		}
		cout<<'\n';
	}
	return 0;
}