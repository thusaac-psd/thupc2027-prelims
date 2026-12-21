#include<bits/stdc++.h>
using namespace std;
int tx;
struct node{
	long long x,y;
};
node a[4],b[4];
node chg(node now,node o,node p,node q){
	return (node){o.x+p.x+q.x-now.x*2,o.y+p.y+q.y-now.y*2};
} 
int d[7]={0,2,1,3,2,1,3};
int wow[4];
__int128 ans1[4],ans2[4];
int f(int id,node r,node s){
	__int128 val1=b[id].x*s.y+a[id].y*s.x-b[id].y*s.x-a[id].x*s.y,fx1=r.x*s.y-r.y*s.x;
	__int128 ok1,ok2;
	ok1=val1/fx1;
	if(ok1*fx1!=val1) return 0;
	__int128 val2=b[id].x-a[id].x-ok1*r.x,fx2=s.x;
	__int128 val3=b[id].y-a[id].y-ok1*r.y,fx3=s.y;
	if((fx2==0&&val2!=0)||(fx3==0&&val3!=0)) return 0;
	if(fx2==0&&val2==0&&fx3==0&&val3==0) wow[id]=1;
	else if(fx2!=0){
		ok2=val2/fx2;
		if(ok2*fx2!=val2) return 0;
	}else{
		ok2=val3/fx3;
		if(ok2*fx3!=val3) return 0;
	}
	if(wow[id]==0){
		ans1[id]=ok1;ans2[id]=ok2;
	} 
	return 1;
} 
int check(){
	node c1=chg(a[2],a[1],a[2],a[3]),c2=chg(a[2],chg(a[1],a[1],a[2],a[3]),a[2],a[3]);
	c1.x-=a[2].x;c1.y-=a[2].y;
	c2.x-=a[2].x;c2.y-=a[2].y;
	for(int i=1;i<=3;i++) wow[i]=0;
	for(int i=1;i<=3;i++){
		if(f(i,c1,c2)==0) return 0;
		if(i!=1&&(wow[i]==0&&wow[i-1]==0&&(ans1[i]!=ans1[i-1]||ans2[i]!=ans2[i-1]))) return 0;
	}
	return 1;
}
int main(){
	scanf("%d",&tx);
	while(tx--){
		for(int i=1;i<=3;i++) scanf("%lld%lld",&a[i].x,&a[i].y);
		for(int i=1;i<=3;i++) scanf("%lld%lld",&b[i].x,&b[i].y);
		int flag=0;
		for(int i=1;i<=6;i++){
			if(check()==1){
				flag=1;break;
			}
			a[d[i]]=chg(a[d[i]],a[1],a[2],a[3]);
		}
		if(flag==1) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}