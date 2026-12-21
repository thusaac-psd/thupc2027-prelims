#include<bits/stdc++.h>
#define int long long 
using namespace std;
int px[10],py[10],qx[10],qy[10];
bool check1() {
	int ax=px[1]-px[2];
	int ay=py[1]-py[2];
	int bx=px[1]-px[3];
	int by=py[1]-py[3];
	int cx=qx[1]-qx[2];
	int cy=qy[1]-qy[2];
	int dx=qx[1]-qx[3];
	int dy=qy[1]-qy[3];
	if(ax!=cx||ay!=cy||bx!=dx||by!=dy) {return 0;}
	return 1;
}
void change() {
	int ax=px[2]-px[1];
	int ay=py[2]-py[1];
	px[1]=px[3]+ax;
	py[1]=py[3]+ay;
}
inline int read() {int x;cin>>x;return x;}
struct node {
	int x,y,flag;
};
bool check2() {
	int dx=px[1]-qx[1];
	int dy=py[1]-qy[1];
	int ax=px[1]-px[2];
	int ay=py[1]-py[2];
	int bx=px[1]-px[3];
	int by=py[1]-py[3];
	if(dx==0&&dy==0) return 1;
	int v1,v2;
	if(ax==0) {
		if(bx==0&&dx!=0) {
			return 0;
		}
		if(dx==0) v2=0;
		else {
			if(dx%bx!=0) return 0;
			v2=dx/bx;
		}
		if((dy-by*v2)%ay!=0) return 0;
		v1=(dy-by*v2)/ay;
	}
	else if(ay==0) {
		if(by==0&&dy!=0) {
			return 0;
		}
		if(dy==0) v2=0;
		else {
			if(dy%by!=0) return 0;
			v2=dy/by;
		}
		if((dx-bx*v2)%ax!=0) return 0;
		v1=(dx-bx*v2)/ax;
	}
	else {
		if(bx==0) {
			if(ax==0&&dx!=0) {
				return 0;
			}
			if(dx==0) v1=0;
			else {
				if(dx%ax!=0) return 0;
				v1=dx/ax;
			}
			if((dy-ay*v1)%by!=0) return 0;
			v2=(dy-ay*v1)/by;
		}
		else if(by==0) {
			if(ay==0&&dy!=0) {
				return 0;
			}
			if(dy==0) v2=0;
			else {
				if(dy%ay!=0) return 0;
				v2=dy/ay;
			}
			if((dx-ax*v1)%bx!=0) return 0;
			v2=(dx-ax*v1)/bx;
		}
		else {
			int k1=ax*ay/__gcd(ax,ay);
			int i=bx*k1/ax-by*k1/ay;
			int val=dx*k1/ax-dy*k1/ay;
			if(val%i!=0) {
				return 0;
			}
			v1=val/i;
			int k2=bx*by/__gcd(bx,by);
			int j=ax*k1/bx-ay*k2/by;
			val=dx*k2/bx-dy*k2/by;
			if(val%j!=0) {
				return 0;
			}
			v2=val/j;
		}
	}
	// cerr<<v1<<" "<<v2<<endl;
	if(v1%3!=v2%3) return 0;
	return 1;
}
void work() {
	px[1]=read();py[1]=read();
	px[2]=read();py[2]=read();
	px[3]=read();py[3]=read();
	qx[1]=read();qy[1]=read();
	qx[2]=read();qy[2]=read();
	qx[3]=read();qy[3]=read();
	int x=check1();
	if(!x) {
		change();
		x=check1();
	}
	if(!x) {
		cout<<"No\n";
		return ;
	}
	if(check2()) {
		cout<<"Yes\n";
	}
	else cout<<"No\n";
}
signed main() {
	int t=read();
	while(t--) work();
	return 0;
}
/*

0 0 2 0 0 2
1 1 3 1 1 3
*/