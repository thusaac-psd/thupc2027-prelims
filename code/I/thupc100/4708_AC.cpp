#include <bits/stdc++.h>
using ll = long long;
#define N 1000010

using namespace std;
const ll mod = 998244353;


struct vect{
	ll x,y;
	void read(){
		cin>>x>>y;
	}
	friend vect operator + (vect a,vect b) {
		return {a.x+b.x , a.y+b.y};
	}
	friend vect operator - (vect a,vect b) {
		return {a.x-b.x , a.y-b.y};
	}
	friend bool operator == (vect a,vect b){
		return a.x==b.x && a.y==b.y;
	}
};

vect a,b,c;
vect p[3];

bool ope(ll a,ll b,ll c,ll d,ll e,ll f){

	ll w = a*d-b*c;

	ll w1 = a*f-b*e;
	ll w2 = e*d-c*f;

	// w = abs(w);
	// w1= abs(w1);
	// w2= abs(w2);

	if(w==0) { // no matching a line !
		ll k1,k2;
		if(a==0) {
			if(e!=0) return 0;
			k1=0;		
		}
		else {
			k1 = e/a;
			if(k1*a != e) return 0;
		}

		if(b==0) {
			if(f!=0) return 0;
			k2=0;
		}
		else {
			k2 = f/b;
			if(k2*b != f) return 0;
		}
		return k1==k2;

	}
	else {
		w = abs(w);
		w1= abs(w1);
		w2= abs(w2);
		return (w1%w==0) && (w2%w==0);
	}

}

bool slv(vect a,vect b,vect c,vect A,vect B,vect C) {

	A = A-a;
	B = B-b;
	C = C-c;

	if(A==B && A==C) {
		c = c-a;
		b = b-a;

		c.x*=3;
		c.y*=3;
		b.x*=3;
		b.y*=3;
		return ope(b.x,b.y , c.x,c.y , A.x,A.y);

	}
	else return 0;

}

// bool check(vect a,vect b,vect c,vect A,vect B,vect C){

// 	if(slv(a,b,c,A,B,C)) return 1;
// 	// if(slv(a,b,c,p[0],p[2],p[1])) return 1;
// 	// if(slv(a,b,c,p[1],p[0],p[2])) return 1;
// 	// if(slv(a,b,c,p[1],p[2],p[0])) return 1;
// 	// if(slv(a,b,c,p[2],p[1],p[0])) return 1;
// 	// if(slv(a,b,c,p[2],p[0],p[1])) return 1;
// 	return 0;

// }

bool calc1(vect a,vect b,vect c,vect A,vect B,vect C){

	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}
	a = b+c-a;
	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}
	b = a+c-b;
	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}
	c = a+b-c;
	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}
	a = b+c-a;
	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}
	b = a+c-b;
	if(slv(a,b,c,A,B,C)) return 1; //{cout<<"Yes\n";return ;}

	return 0;
} 

void solve(){

	a.read();
	b.read();
	c.read();
	p[0].read();
	p[1].read();
	p[2].read();


	if(calc1(a,b,c,p[0],p[1],p[2])) {cout<<"Yes\n";return ;}
	b = a+c-b;
	c = a+b-c;
	if(calc1(c,a,b,p[2],p[0],p[1])) {cout<<"Yes\n";return ;}
	a = b+c-a;
	b = a+c-b;
	if(calc1(b,c,a,p[1],p[2],p[0])) {cout<<"Yes\n";return ;}




	cout<<"No\n";


}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int T=1;
	cin>>T;
	while(T--) solve();


	return 0;
}
/*






*/