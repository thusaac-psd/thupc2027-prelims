#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct vertex{ll x,y;};

vertex operator+(vertex a,vertex b){
	return {a.x+b.x,a.y+b.y};
}
vertex operator-(vertex a,vertex b){
	return {a.x-b.x,a.y-b.y};
}

bool operator!=(vertex a,vertex b){
	return (a.x!=b.x)||(a.y!=b.y);
}

bool operator==(vertex a,vertex b){
	return (a.x==b.x)&&(a.y==b.y);
}

bool check(vertex a,vertex b,vertex c,vertex i,vertex j,vertex k){
	if(a-b!=i-j) return false;
	if(a-c!=i-k) return false;
	if(i==a) return true;
	vertex u = b-a,v = c-a,w = i-a;
	__int128 xp = (__int128)v.x*w.y-(__int128)w.x*v.y,yp = (__int128)w.x*u.y-(__int128)u.x*w.y,q = (__int128)v.x*u.y-(__int128)u.x*v.y;
	if(xp%q!=0) return false;
	if(yp%q!=0) return false;
	xp /= q;yp /= q;
	return (xp-yp)%3==0;
}

bool work(vertex a,vertex b,vertex c,vertex i,vertex j,vertex k){
	if(check(a,b,c,i,j,k)) return true;
	a = b+c-a;
	if(check(a,b,c,i,j,k)) return true;
	c = a+b-c;
	if(check(a,b,c,i,j,k)) return true;
	b = a+c-b;
	if(check(a,b,c,i,j,k)) return true;
	a = b+c-a;
	if(check(a,b,c,i,j,k)) return true;
	c = a+b-c;
	return check(a,b,c,i,j,k);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int t;
	cin>>t;
	while(t--){
		vertex a,b,c,i,j,k;
		cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
		cin>>i.x>>i.y>>j.x>>j.y>>k.x>>k.y;
		cout<<(work(a,b,c,i,j,k)?"Yes":"No")<<'\n';
	}
	return 0;
}