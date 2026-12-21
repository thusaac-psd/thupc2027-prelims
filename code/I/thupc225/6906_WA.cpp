#include<bits/stdc++.h>
using namespace std;

const double eps=1e-8;
int T;
struct node{
	double x,y;
	node friend operator-(node x,node y){
		return {x.x-y.x,x.y-y.y};
	}
}a,b,c,d,e,f;

int check(node x,node y,node x2,node y2){
	return x.x-y.x==x2.x-y2.x&&x.y-y.y==x2.y-y2.y;
}

double dis(node x,node y){
	return pow((x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y),0.5);
}

double h(node x,node y,node z){
	node a={x.x-y.x,x.y-y.y};
	node b={z.x-y.x,z.y-y.y};
	return fabs(double(2*(a.x*b.x+a.y*b.y))/dis(x,y));
}

int cp(double x,double y){
	return fabs(x-y)<=eps;
}

double cross(node a,node b){return a.x*b.y-a.y*b.x;}

int sgn(double x){return fabs(x)<=eps;}
int zheng(double x){return sgn(x-int(x))||sgn(x-int(x)+1)||sgn(x-int(x)-1);}

node crosspoint(node a,node b,node c,node d){//ab 交 cd
	double s1=cross(b-a,c-a);
	double s2=cross(b-a,d-a);
	return {(c.x*s2-d.x*s1)/(s2-s1),(c.y*s2-d.y*s1)/(s2-s1)};
}

int relation(node a,node b,node c,node d){
	int x=(a-b).x,y=(a-b).y;
	int x2=(c-d).x,y2=(c-d).y;
	if(x*y2==y*x2)return 1;
	return 0;
}

int main(){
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
		if(check(a,b,d,e)&&check(a,c,d,f)&&check(b,c,e,f)){
			int sum=0;
			if(relation(a,b,e,f))goto nxt;
			node x=crosspoint(a,b,e,f); 
			if(!zheng((x.x-b.x)/(b.x-a.x)))goto nxt;
			sum+=(x.x-b.x)/(b.x-a.x);
			if(!zheng((x.y-e.y)/(f.y-e.y)))goto nxt;
			sum-=(x.y-e.y)/(f.y-e.y);
			sum=((sum%3)+3)%3;
			if(!sum){
				cout<<"Yes\n";
				continue;
			}
		}nxt:;
		d.x=e.x+f.x-d.x;
		d.y=e.y+f.y-d.y;
		if(check(a,b,d,e)&&check(a,c,d,f)&&check(b,c,e,f)){
			int sum=0;
			if(relation(a,b,e,f))goto nxt2;
			node x=crosspoint(a,b,e,f); 
			if(!zheng((x.x-b.x)/(b.x-a.x)))goto nxt2;
			sum+=(x.x-b.x)/(b.x-a.x);
			if(!zheng((x.y-e.y)/(f.y-e.y)))goto nxt2;
			sum-=(x.y-e.y)/(f.y-e.y);
			sum=((sum%3)+3)%3;
			if(!sum){
				cout<<"Yes\n";
				continue;
			}
		}
		nxt2:;
		cout<<"No\n";
	}
	return 0;
}