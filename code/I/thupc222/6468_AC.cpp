#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i8=__int128;
ll T;
struct node{
	ll x,y;
};
node a[11],b[11];
i8 calc(i8 x,i8 y,i8 ax,i8 ay){
	return x*ay-y*ax;
}
i8 abss(i8 a){
	return a<0?-a:a;
}
i8 chk(i8 x,i8 y,i8 ax,i8 ay,i8 bx,i8 by){
	i8 d=calc(ax,ay,bx,by);
	if(d){
		return calc(x,y,bx,by)%d==0&&calc(ax,ay,x,y)%d==0;
	}
	if(ax||ay){
		if(calc(ax,ay,x,y)){
			return 0;
		}
	}
	else if(bx||by){
		if(calc(bx,by,x,y)){
			return 0;
		}
	}
	else{
		if(x==0&&y==0){
			return 1;
		}
		return 0;
	}
	if(ax||bx){
		i8 g=__gcd(abss(ax),abss(bx));
		if(x%g==0){
			return 1;
		}
		else{
			return 0;
		}
	}
	else{
		i8 g=__gcd(abss(ay),abss(by));
		if(y%g==0){
			return 1;
		}
		else{
			return 0;
		}
	}
}
node t[11];
void sol(){
	for(i8 i=1;i<=3;i++){
		cin>>a[i].x>>a[i].y;
	}
	for(i8 i=1;i<=3;i++){
		cin>>b[i].x>>b[i].y;
	}
	i8 ax=a[2].x-a[1].x;
	i8 ay=a[2].y-a[1].y;
	i8 bx=a[3].x-a[2].x;
	i8 by=a[3].y-a[2].y;
	i8 p[11]={0,1,2,3,0};
	do{
		i8 s=1;
		for(i8 i=1;i<=3;i++){
			for(i8 j=i+1;j<=3;j++){
				if(p[i]>p[j]){
					s=-s;
				}
			}
		}
		for(i8 i=1;i<=3;i++){
			t[i].x=b[i].x-a[1].x-s*(a[p[i]].x-a[1].x);
			t[i].y=b[i].y-a[1].y-s*(a[p[i]].y-a[1].y);
		}
		if(t[1].x!=t[2].x||t[1].x!=t[3].x||t[1].y!=t[2].y||t[1].y!=t[3].y){
			continue;
		}
		i8 r=1;
		while(p[r]!=1){
			r++;
		}
		r--;
		if(chk(t[1].x-r*bx,t[1].y-r*by,ax-bx,ay-by,3*bx,3*by)){
			cout<<"YES\n";
			return;
		}
	}
	while(next_permutation(p+1,p+4));
	cout<<"No\n";
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		sol();
	}
	
	
	return 0;
}