#include<bits/stdc++.h>
using namespace std;

const __int128 inf=1e18;
int T;
struct node{
	__int128 x,y;
	node friend operator-(node x,node y){
		return {x.x-y.x,x.y-y.y};
	}
}a,b,c,d,e,f;

__int128 _abs(__int128 x){
	if(x<0)return -x;
}

__int128 check(node x,node y,node x2,node y2){
	return x.x-y.x==x2.x-y2.x&&x.y-y.y==x2.y-y2.y;
}

__int128 cross(node a,node b){return a.x*b.y-a.y*b.x;}
__int128 cross2(node a,node b){return a.x*b.x-a.y*b.y;}

node crosspoint(node a,node b,node c,node d){//ab 交 cd
	__int128 s1=cross(b-a,c-a);
	__int128 s2=cross(b-a,d-a);
	if(_abs(c.x*s2-d.x*s1)%_abs(s2-s1)||_abs(c.y*s2-d.y*s1)%_abs(s2-s1))return {inf,inf}; 
	return {(c.x*s2-d.x*s1)/(s2-s1),(c.y*s2-d.y*s1)/(s2-s1)};
}

__int128 relation(node a,node b,node c,node d){
	__int128 x=(a-b).x,y=(a-b).y;
	__int128 x2=(c-d).x,y2=(c-d).y;
	if(x*y2==y*x2)return 1;
	return 0;
}

__int128 check2(){
	if(check(a,b,d,e)&&check(a,c,d,f)&&check(b,c,e,f)){
		__int128 sum=0;node x;
		if(relation(a,b,e,f))x=f;
		else x=crosspoint(a,b,e,f);
		if(x.x==inf&&x.y==inf)return 10;
//		cout<<x.x<<' '<<x.y<<endl;
		if(b.x!=a.x){
			if(_abs(x.x-b.x)%_abs(b.x-a.x))return 10;
			sum+=(x.x-b.x)/(b.x-a.x);
		}else if(b.y!=a.y){
			if(_abs(x.y-b.y)%_abs(b.y-a.y))return 10;
			sum+=(x.y-b.y)/(b.y-a.y);
		}
		if(f.y!=e.y){
			if(_abs(x.y-e.y)%_abs(f.y-e.y))return 10;
			sum-=(x.y-e.y)/(f.y-e.y);
		}else if(f.x!=e.x){
			if(_abs(x.x-e.x)%_abs(f.x-e.x))return 10;
			sum-=(x.x-e.x)/(f.x-e.x);
		}
		sum=((sum%3)+3)%3;
		return sum;
	}return 10;
}

__int128 check3(){
	if(check2()==0)return 1;
	node t;
	t=a;a=b;b=c;c=t;
	if(check2()==2)return 1;
	t=a;a=b;b=c;c=t;
	if(check2()==1)return 1;
	t=a;a=b;b=c;c=t;
	return 0;
}

main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		int x,y;
		cin>>x>>y;a.x=x;a.y=y;
		cin>>x>>y;b.x=x;b.y=y;
		cin>>x>>y;c.x=x;c.y=y;
		cin>>x>>y;d.x=x;d.y=y;
		cin>>x>>y;e.x=x;e.y=y;
		cin>>x>>y;f.x=x;f.y=y;
		if(check3()){
			cout<<"Yes\n";
			continue;
		}
		d.x=e.x+f.x-d.x;
		d.y=e.y+f.y-d.y;
		if(check3()){
			cout<<"Yes\n";
			continue;
		}
		d.x=e.x+f.x-d.x;
		d.y=e.y+f.y-d.y;
		e.x=d.x+f.x-e.x;
		e.y=d.y+f.y-e.y;
		if(check3()){
			cout<<"Yes\n";
			continue;
		}
		e.x=d.x+f.x-e.x;
		e.y=d.y+f.y-e.y;
		f.x=e.x+d.x-f.x;
		f.y=e.y+d.y-f.y;
		if(check3()){
			cout<<"Yes\n";
			continue;
		}
		f.x=e.x+d.x-f.x;
		f.y=e.y+d.y-f.y;
		cout<<"No\n";
	}
	return 0;
}