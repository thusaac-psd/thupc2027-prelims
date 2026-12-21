#include <bits/stdc++.h>
#define ll __int128
#define int ll
using namespace std;
long long t;
ll x[3],y[3],u[3],v[3]; 
void flip(int u){
	x[u]=x[0]+x[1]+x[2]-2*x[u];
	y[u]=y[0]+y[1]+y[2]-2*y[u];
}
void exgcd(ll a,ll b,ll &x,ll &y){
	if(!b) x=1,y=0;
	else{
    	exgcd(b,a%b,y,x);
    	y-=x*(a/b);
	}
}
bool check(){
	for(int i=0;i<3;i++)
		for(int j=0;j<i;j++)
			if(x[i]-x[j]!=u[i]-u[j]||y[i]-y[j]!=v[i]-v[j])
				return 0;
	ll X[2]={x[1]-x[0],x[2]-x[0]},Y[2]={y[1]-y[0],y[2]-y[0]};
	X[0]*=3,X[1]*=3,Y[0]*=3,Y[1]*=3;
	ll tx=u[0]-x[0],ty=v[0]-y[0];
	if((X[0]||X[1])&&tx%__gcd(X[0],X[1])) return 0;
	if(tx&&!X[0]&&!X[1]) return 0;
	if(!X[0]&&!X[1]){
		if((Y[0]||Y[1])&&ty%__gcd(Y[0],Y[1])) return 0;
		if(ty&&!Y[0]&&!Y[1]) return 0;
		return 1;
	}
	ll a,b,d=__gcd(X[0],X[1]);
	exgcd(X[0],X[1],a,b);
	ty-=a*tx/d*Y[0],ty-=b*tx/d*Y[1];
	ll yy=Y[0]*X[1]/d-Y[1]*X[0]/d;
//	Y[0]*=X[1]/d,Y[1]*=X[0]/d;
	if(yy&&ty%yy) return 0;
	if(ty&&!yy) return 0;
	return 1;
}
bool Check(){
	ll X[2]={x[1]-x[0],x[2]-x[0]},Y[2]={y[1]-y[0],y[2]-y[0]};
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++)
			x[j]+=(X[0]+X[1])*i,y[j]+=(Y[0]+Y[1])*i;
		if(check()) return 1;
		for(int j=0;j<3;j++)
			x[j]-=(X[0]+X[1])*i,y[j]-=(Y[0]+Y[1])*i;
	}
	return 0;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>t;
	while(t--){
		long long tx,ty;
		for(int i=0;i<3;i++) cin>>tx>>ty,x[i]=tx,y[i]=ty;
		for(int i=0;i<3;i++) cin>>tx>>ty,u[i]=tx,v[i]=ty;
		if(Check()) cout<<"Yes\n";
		else{
			flip(0);
			if(Check()) cout<<"Yes\n";
			else{
				flip(1);
				if(Check()) cout<<"Yes\n";
				else{
					flip(2);
					if(Check()) cout<<"Yes\n";
					else{
						flip(0);
						if(Check()) cout<<"Yes\n";
						else{
							flip(1);
							if(Check()) cout<<"Yes\n";
							else cout<<"No\n";
						}
					}
				}
			}
		} 
	}
	return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1
*/