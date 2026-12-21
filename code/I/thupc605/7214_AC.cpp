#include<bits/stdc++.h>
using namespace std;
struct node{
	long long x,y;
	int idx;
	inline void read(int k){
		scanf("%lld%lld",&x,&y),idx=k;
	}
}a[3],b[3];
int t;
inline bool cmp(node x,node y){
	return x.x==y.x?x.y<y.y:x.x<y.x;
}
inline bool check(){
	long long n1,n2;
	sort(a,a+3,cmp),sort(b,b+3,cmp);
	if(a[0].x-a[1].x!=b[0].x-b[1].x||a[0].y-a[1].y!=b[0].y-b[1].y||
	   a[0].x-a[2].x!=b[0].x-b[2].x||a[0].y-a[2].y!=b[0].y-b[2].y) return 0;
	long long dx1=a[0].x-a[1].x,dy1=a[0].y-a[1].y,dx2=a[0].x-a[2].x,dy2=a[0].y-a[2].y;
	if((((b[0].x-a[0].x)*dy1-(b[0].y-a[0].y)*dx1)%(dx2*dy1-dy2*dx1))||
	   (((b[0].x-a[0].x)*dy2-(b[0].y-a[0].y)*dx2)%(dx1*dy2-dy1*dx2))) return 0;
	n1=((b[0].x-a[0].x)*dy2-(b[0].y-a[0].y)*dx2)/(dx1*dy2-dy1*dx2);
	n2=((b[0].x-a[0].x)*dy1-(b[0].y-a[0].y)*dx1)/(dx2*dy1-dx1*dy2);
	n1=(n1%3+3)%3,n2=(n2%3+3)%3;
	int x=a[0].idx,y=a[1].idx,z=a[2].idx;
	while(n1--) swap(x,y),swap(x,z);
	while(n2--) swap(x,z),swap(x,y);
	return x==b[0].idx&&y==b[1].idx&&z==b[2].idx;
}
int main(){
	cin>>t;
	while(t--){
		a[0].read(0),a[1].read(1),a[2].read(2),b[0].read(0),b[1].read(1),b[2].read(2);
		if(check()){printf("Yes\n");continue;}
		a[0].x=a[1].x+a[2].x-a[0].x,a[0].y=a[1].y+a[2].y-a[0].y;
		if(check()) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}