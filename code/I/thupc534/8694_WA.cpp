#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,xxa,yya,xxb,yyb,xxc,yyc,ua,va,ub,vb,uc,vc;
inline void exgcd(int a,int b,int &x,int &y){
	if(b==0) x=1,y=0;
	else{
		exgcd(b,a%b,y,x);
		y-=a/b*x;
	}
	return;
}
inline int check(int xa,int ya,int xb,int yb,int xc,int yc){
	int dxx=(xc-xa)+(xc-xb),dxy=(yc-ya)+(yc-yb);
	int dyx=(xc-xb)+(xa-xb),dyy=(yc-yb)+(ya-yb);
	int dx=ua-xa,dy=va-ya,p=0,q=0;
	if(dxx*dyy==dyx*dxy && dyx*dy==dx*dyy){
		int k=__gcd(abs(dxx),abs(dyx));
		if(k>abs(dx) || abs(dx)%k) return 0;
		exgcd(dxx,dyx,p,q);
		p*=dx/k,q*=dx/k;
	}
	else{
		int a=dyy*dx-dyx*dy,b=dyy*dxx-dyx*dxy;
		if(b==0 && a==0) a=0,b=1;
		else if(b==0 || abs(a)%abs(b)){
			return 0;
		}
		p=a/b;
		a=dx-dxx*p,b=dyx;
		if(b==0 && a==0) a=0,b=1;
		else if(b==0 || abs(a)%abs(b)){
			return 0;
		}
		q=a/b;
	}
	xa+=dxx*p+dyx*q,ya+=dxy*p+dyy*q;
	xb+=dxx*p+dyx*q,yb+=dxy*p+dyy*q;
	xc+=dxx*p+dyx*q,yc+=dxy*p+dyy*q;
	if(xa!=ua || ya!=va || xb!=ub || yb!=vb || xc!=uc || yc!=vc){
		return 0;
	}
	return 1;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> t;
	while(t--){
		cin >> xxa >> yya >> xxb >> yyb >> xxc >> yyc;
		cin >> ua >> va >> ub >> vb >> uc >> vc;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		xxa=xxb+xxc-xxa,yya=yyb+yyc-yya;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		xxc=xxa+xxb-xxc,yyc=yya+yyb-yyc;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		xxa=xxb+xxc-xxa,yya=yyb+yyc-yya;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		xxc=xxa+xxb-xxc,yyc=yya+yyb-yyc;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		xxa=xxb+xxc-xxa,yya=yyb+yyc-yya;
		if(check(xxa,yya,xxb,yyb,xxc,yyc)){
			cout<<"Yes\n";
			continue;
		}
		cout<<"No\n";
	}
	return 0;
}
/*
xa ya xb yb xc yc

dxx*p+dyx*q=dx
dxy*p+dyy*q=dy

(dyy*dxx-dyx*dxy)*p=dyy*dx-dyx*dy
p=(dyy*dx-dyx*dy)/(dyy*dxx-dyx*dxy)

dyx*q=dx-dxx*p
q=(dx-dxx*p)/dyx


dxx*p+dyx*q=dx

dxx*dyy==dyx*dxy && dyx*dy==dx*dyy

*/