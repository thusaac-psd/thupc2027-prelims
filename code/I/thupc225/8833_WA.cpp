#include<bits/stdc++.h>
using namespace std;

const long double eps=1e-9;
long long T;
struct node{
	long double x,y;
	node friend operator-(node x,node y){
		return {x.x-y.x,x.y-y.y};
	}
}a,b,c,d,e,f;

long long check(node x,node y,node x2,node y2){
	return x.x-y.x==x2.x-y2.x&&x.y-y.y==x2.y-y2.y;
}

//long double dis(node x,node y){
//	return pow((x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y),0.5);
//}
//
//long double h(node x,node y,node z){
//	node a={x.x-y.x,x.y-y.y};
//	node b={z.x-y.x,z.y-y.y};
//	return fabs(long double(2*(a.x*b.x+a.y*b.y))/dis(x,y));
//}

//long long cp(long double x,long double y){
//	return fabs(x-y)<=eps;
//}

long double cross(node a,node b){return a.x*b.y-a.y*b.x;}

long long sgn(long double x){return fabs(x)<=eps;}
long long zheng(long double x){return sgn(x-ceill(x))||sgn(x-ceill(x)+1)||sgn(x-ceill(x)-1);}

node crosspoint(node a,node b,node c,node d){//ab 交 cd
	long double s1=cross(b-a,c-a);
	long double s2=cross(b-a,d-a);
	return {(c.x*s2-d.x*s1)/(s2-s1),(c.y*s2-d.y*s1)/(s2-s1)};
}

long long relation(node a,node b,node c,node d){
	long long x=(a-b).x,y=(a-b).y;
	long long x2=(c-d).x,y2=(c-d).y;
	if(x*y2==y*x2)return 1;
	return 0;
}


long long check2(){
	if(check(a,b,d,e)&&check(a,c,d,f)&&check(b,c,e,f)){
		long long sum=0;node x;
		if(relation(a,b,e,f))x=f;
		else x=crosspoint(a,b,e,f);
//		cout<<x.x<<' '<<x.y<<endl;
		if(b.x!=a.x){
			if(!zheng((x.x-b.x)/(b.x-a.x)))return 10;
			sum+=(x.x-b.x)/(b.x-a.x);
		}else if(b.y!=a.y){
			if(!zheng((x.y-b.y)/(b.y-a.y)))return 10;
			sum+=(x.y-b.y)/(b.y-a.y);
		}
		if(f.y!=e.y){
			if(!zheng((x.y-e.y)/(f.y-e.y)))return 10;
			sum-=(x.y-e.y)/(f.y-e.y);
		}else if(f.x!=e.x){
			if(!zheng((x.x-e.x)/(f.x-e.x)))return 10;
			sum-=(x.x-e.x)/(f.x-e.x);
		}
		sum=((sum%3)+3)%3;
		return sum;
	}return 10;
}

long long check3(){
	if(check2()==0)return 1;
	node t;
	t=a;a=b;b=c;c=t;
	if(check2()==2)return 1;
	t=a;a=b;b=c;c=t;
	if(check2()==1)return 1;
	return 0;
}

main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>a.x>>a.y;
		cin>>b.x>>b.y;
		cin>>c.x>>c.y;
		cin>>d.x>>d.y;
		cin>>e.x>>e.y;
		cin>>f.x>>f.y;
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
		cout<<"No\n";
	}
	return 0;
}