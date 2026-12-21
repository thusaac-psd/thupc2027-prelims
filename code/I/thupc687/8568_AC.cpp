#include<bits/stdc++.h>
using namespace std;

#define int long long
struct pii{
	int x,y,i;
	pii(){}
	pii(int x,int y,int i=0):x(x),y(y),i(i){}
	void print()const{cout<<x<<' '<<y<<' '<<i<<endl;}
};
pii read(int i){
	int x,y;cin>>x>>y;
	return{x,y,i};
}
bool operator<(pii a,pii b){
	return a.x==b.x?a.y<b.y:a.x<b.x;
}
bool operator==(pii a,pii b){
	return a.x==b.x&&a.y==b.y;
}
bool operator!=(pii a,pii b){
	return a.x!=b.x||a.y!=b.y;
}
pii operator+(pii a,pii b){
	return{a.x+b.x,a.y+b.y};
}
pii operator-(pii a,pii b){
	return{b.x-a.x,b.y-a.y};
}
pii operator*(pii a,int b){
	return{a.x*b,a.y*b};
} 
pii fan(pii a,pii b,pii c){
	return{a.x+b.x-c.x,a.y+b.y-c.y,c.i};
}

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;
	while(T--){
		pii A=read(0),B=read(1),C=read(2);
		pii U=read(0),V=read(1),W=read(2);
		pii a[3]={A,B,C};
		pii b[3]={U,V,W};
		sort(a,a+3);sort(b,b+3);
		if(a[0]-b[0]!=a[1]-b[1]||a[1]-b[1]!=a[2]-b[2])
			b[2]=fan(b[0],b[1],b[2]),sort(b,b+3);
		if(a[0]-b[0]!=a[1]-b[1]||a[1]-b[1]!=a[2]-b[2]){
			cout<<"No\n";
			continue;
		}
//		for(int i=0;i<3;i++)a[i].print();
//		for(int i=0;i<3;i++)b[i].print();
		pii u=a[1]-a[0],v=a[2]-a[0];
		pii w=a[0]-b[0];
		int p=(w.y*v.x-w.x*v.y)/(v.x*u.y-u.x*v.y);
		int q=(w.y*u.x-w.x*u.y)/(v.y*u.x-v.x*u.y);
//		u.print(),v.print(),w.print();
//		cout<<p<<' '<<q<<endl;
		if(u*p+v*q!=w){
			cout<<"No\n";
			continue;
		}
		int cur=b[0].i;
		int dv=b[2].i-b[0].i;
		cur+=q*dv;
		int du=b[1].i-b[0].i;
		cur+=p*du;
		cur%=3;
		cur+=3;
		cur%=3;
		if(cur!=a[0].i){
			cout<<"No\n";
			continue;
		}
		cur=b[1].i;
		cur+=q*dv;
		cur+=p*du;
		cur%=3;
		cur+=3;
		cur%=3;
		if(cur!=a[1].i){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
	}
}