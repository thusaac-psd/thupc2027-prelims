#include<bits/stdc++.h>
#define N 105
#define M 2000005
#define ll long long
#define D long double
using namespace std;
int T;
int xi,yi,xj,yj,xk,yk;
int XI,YI,XJ,YJ,XK,YK;
ll dis(ll xi,ll yi,ll xj,ll yj){
	return (xi-xj)*(xi-xj)+(yi-yj)*(yi-yj);
}
vector<ll> p,pp;
struct node{
	int x,y;
};
node operator -(node x,node y){
	return {x.x-y.x,x.y-y.y};
}
node operator +(node x,node y){
	return {x.x+y.x,x.y+y.y};
}
node o1,o2;
bool ck(node x,node a){
	a=a-x;
	node y=o1,z=o2;
	ll a1=y.x,b1=z.x,c1=a.x;
	ll a2=y.y,b2=z.y,c2=a.y;
	//cout<<a1<<' '<<b1<<' '<<c1<<' '<<a2<<' '<<b2<<' '<<c2<<'\n';
	if((c1*a2-c2*a1)%(b1*a2-b2*a1)!=0){
		return 0;
	} 
	if((c1*b2-c2*b1)%(a1*b2-a2*b1)!=0){
		return 0;
	}
	return 1;
	ll xx=(c1*a2-c2*a1)/(b1*a2-b2*a1),yy=(c1*b2-c2*b1)/(a1*b2-a2*b1);
	return (xx+yy)%3==0;
}
int main(){
	cin>>T;
	while(T--){
		cin>>xi>>yi>>xj>>yj>>xk>>yk;
		cin>>XI>>YI>>XJ>>YJ>>XK>>YK;
		p.push_back(dis(xi,yi,xj,yj));
		p.push_back(dis(xk,yk,xj,yj));
		p.push_back(dis(xi,yi,xk,yk));
		pp.push_back(dis(XI,YI,XJ,YJ));
		pp.push_back(dis(XK,YK,XJ,YJ));
		pp.push_back(dis(XI,YI,XK,YK));
		sort(p.begin(),p.end()),sort(pp.begin(),pp.end());
		if(pp!=p){
			cout<<"No\n";
		}
		else{
			
			node i={xi,yi},j={xj,yj},k={xk,yk};
			node ii={XI,YI},jj={XJ,YJ},kk={XK,YK};
			o1=j+k-i-i,o2=i+k-j-j;
			if(ck(i,ii) and ck(j,jj) and ck(k,kk)) cout<<"Yes\n";
			else cout<<"No\n";
		}
		pp.clear(),p.clear();
	}
	return 0;
}