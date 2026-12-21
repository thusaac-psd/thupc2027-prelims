#include<bits/stdc++.h>
#define int long long
using namespace std;
int t;
int p[3][3]={
{0,1,2},
{1,2,0},
{2,0,1}};
struct node{
	int x,y;
	void input(){
		scanf("%lld %lld",&x,&y);
	}
	node operator -(const node &o)const{
		return {x-o.x,y-o.y};
	}
	node operator +(const node &o)const{
		return {x+o.x,y+o.y};
	}
	bool operator ==(const node &o)const{
		return x==o.x&&y==o.y;
	}
}s[3],ss[3];
bool check(node g,node aa,node bb,int val){
	int a,b,c,d,e,f;
	a=aa.x;
	b=aa.y;
	c=bb.x;
	d=bb.y;
	e=g.x;
	f=g.y;
//	printf("check %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",a,b,c,d,e,f,val,(e*d-c*f)/(a*d-b*c),(b*e-a*f)/(b*c-a*d)); 
	return (e*d-c*f)%(a*d-b*c)==0&&(b*e-a*f)%(b*c-a*d)==0&&(((e*d-c*f)/(a*d-b*c)+(b*e-a*f)/(b*c-a*d))%3+3)%3==val;
}
bool work(){
	for(int cnt=0;cnt<3;cnt++){
		bool flag=1;
		for(int i=1;i<3;i++){
			flag&=(s[i]-s[i-1]==ss[p[cnt][i]]-ss[p[cnt][i-1]]);
		}
		if(flag){
//			printf("flag1 %lld %lld %lld %lld\n",s[0].x,s[0].y,ss[p[cnt][0]].x,ss[p[cnt][0]].y);
			if(check(ss[p[cnt][0]]-s[0],s[1]-s[0],s[2]-s[1],cnt)){
				return 1;
			}
		}
	}
	return 0;
}
signed main(){
	scanf("%lld",&t);
	while(t--){
		for(int i=0;i<3;i++){
			s[i].input();
		}
		for(int i=0;i<3;i++){
			ss[i].input();
		}
		if(work()){
			printf("Yes\n");
		}
		else{
			s[0]=s[1]+s[2]-s[0];
			if(work()){
				printf("Yes\n");
			}
			else{
				printf("No\n");
			}
		}
	}
	return 0;
}