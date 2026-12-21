#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define y1 iakioi
ll x1,y1,x2,y2,x3,y3;
ll xa,ya,xb,yb,xc,yc;
struct node{
	ll x,y,z,w;
	node(ll _x=0,ll _y=0,ll _z=0,ll _w=0){
		x=_x,y=_y,z=_z,w=_w;
	}
	bool operator ==(const node& p ) const{
		return x==p.x && y==p.y && z==p.z && w==p.w;
	}
};
node ok[25]={
	node(1,0,1,-1),node(1,-1,1,0),
	node(0,-1,1,-1),node(1,-1,0,-1),
	node(-1,0,0,-1),node(0,-1,-1,0),
	node(-1,0,-1,1),node(-1,1,-1,0),
	node(-1,1,0,1),node(0,1,-1,1),
	node(0,1,1,0),node(1,0,0,1)
};
void my_main(){
	cin>>x1>>y1>>x2>>y2>>x3>>y3;
	cin>>xa>>ya>>xb>>yb>>xc>>yc;
	x1-=x3; y1-=y3; x2-=x3; y2-=y3;
	// printf("(%lld,%lld),(%lld,%lld)\n",x1,y1,x2,y2);
	xa-=x3; ya-=y3; xb-=x3; yb-=y3;xc-=x3; yc-=y3;
	ll grid=x1*y2-x2*y1;
	ll Aa=xa*y2-x2*ya,Ba=x1*ya-xa*y1;
	// printf("grid=%lld\n",grid);
	if(Aa%grid!=0 || Ba%grid!=0){
		printf("No\n");
		return;
	}
	Aa/=grid,Ba/=grid;
	if(((Aa+2*Ba)%3+3)%3!=1){
		printf("No\n");
		return;
	}
	// printf("Aa=%lld Ba=%lld\n",Aa,Ba);
	ll Ab=xb*y2-x2*yb,Bb=x1*yb-xb*y1;
	if(Ab%grid!=0 || Bb%grid!=0){
		printf("No\n");
		return;
	}
	Ab/=grid,Bb/=grid;
	if(((Ab+2*Bb)%3+3)%3!=2){
		printf("No\n");
		return;
	}
	// printf("Ab=%lld Bb=%lld\n",Ab,Bb);
	ll Ac=xc*y2-x2*yc,Bc=x1*yc-xc*y1;
	if(Ac%grid!=0 || Bc%grid!=0){
		printf("No\n");
		return;
	}
	Ac/=grid,Bc/=grid;
	if(((Ac+2*Bc)%3+3)%3!=0){
		printf("No\n");
		return;
	}
	// printf("Ac=%lld Bc=%lld\n",Ac,Bc);
	Ab-=Ac,Bb-=Bc;
	Aa-=Ac,Ba-=Bc;
	for(int i=0;i<12;i++){
		if(node(Aa,Ba,Ab,Bb)==ok[i]){
			printf("Yes\n");
			return;
		}
	}
	printf("No\n");
}
int main(){
	int qwq;
	cin>>qwq;
	while(qwq--) my_main();
	return 0;
}