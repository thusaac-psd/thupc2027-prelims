#include<bits/stdc++.h>
#define ints __int128
#define int long long
using namespace std;
inline ints read(){
	ints x=0,f=1;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
struct point{
	ints x,y,i;
}p[4],q[4],d[4];
bool veq(point x,point y){
	return (x.x==y.x)&&(x.y==y.y);
}
bool cmp(point x,point y){
	if(x.x!=y.x)return x.x<y.x;
	return x.y<y.y;
}
//???1???aà′×?×??oD′μ? https://www.luogu.com.cn/record/306077723 
#define eps 1e-4
long double a[5][5];
ints gauss(){
	a[1][1]=p[2].x-p[1].x;a[1][2]=p[3].x-p[1].x;a[1][3]=d[1].x;
	a[2][1]=p[2].y-p[1].y;a[2][2]=p[3].y-p[1].y;a[2][3]=d[1].y;
	for(ints i=1;i<=2;i++){
		ints id=i;
		for(ints j=i+1;j<=2;j++)if(fabs(a[j][i])>fabs(a[id][i]))id=j;
		if(fabs(a[id][i])<=eps){
			return -1;
		}
		if(id!=i)for(ints j=1;j<=2+1;j++)swap(a[id][j],a[i][j]);
		for(ints j=2+1;j>=i;j--)a[i][j]/=a[i][i];
		for(ints j=1;j<=2;j++){
			if(j!=i){
				long double q=a[j][i];
				for(ints k=1;k<=3;k++)a[j][k]-=q*a[i][k];
			}
		}
	}
	return 0;
}
void mzn(){
	ints t1=p[1].i,t2=p[2].i,t3=p[3].i;
	p[1].i=t2;p[2].i=t3;p[3].i=t1;
}
void mzs(){
	ints t1=p[1].i,t2=p[2].i,t3=p[3].i;
	p[1].i=t3;p[2].i=t1;p[3].i=t2;
}
bool check(){
	for(ints i=1;i<=3;i++)d[i].x=q[i].x-p[i].x,d[i].y=q[i].y-p[i].y;
	if((!veq(d[1],d[2]))||(!veq(d[2],d[3])))return 0;
	if(gauss()==-1)return 0;
	ints k1=round(a[1][3]),k2=round(a[2][3]);
	ints l2x=p[2].x-p[1].x,l3x=p[3].x-p[1].x;
	ints l2y=p[2].y-p[1].y,l3y=p[3].y-p[1].y;
	if(k1*l2x+k2*l3x!=d[1].x)return 0;
	if(k1*l2y+k2*l3y!=d[1].y)return 0;
	k1%=3;k2%=3;
//	puts("chihaya");
//	cerr<<k1<<" "<<k2<<endl;
	if(k1>0)for(ints i=1;i<=k1;i++)mzn();
	else if(k1<0)for(ints i=1;i<=-k1;i++)mzs();
	if(k2>0)for(ints i=1;i<=k2;i++)mzs();
	else if(k2<0)for(ints i=1;i<=-k2;i++)mzn();
//	puts("anon");
//	for(ints i=1;i<=3;i++)cerr<<p[i].i<<" "<<q[i].i<<endl;
	for(ints i=1;i<=3;i++)if(p[i].i!=q[i].i)return 0;
	return 1;
}
signed main(){
	ints t=read();
	while(t--){
		for(ints i=1;i<=3;i++)p[i].x=read(),p[i].y=read(),p[i].i=i;
		for(ints i=1;i<=3;i++)q[i].x=read(),q[i].y=read(),q[i].i=i;
		sort(p+1,p+3+1,cmp);
		sort(q+1,q+3+1,cmp);
		bool ans=0;
		ans|=check();
		p[1].x=p[2].x+p[3].x-p[1].x;
		p[1].y=p[2].y+p[3].y-p[1].y;
		sort(p+1,p+3+1,cmp);
		ans|=check();
		if(ans)puts("Yes");
		else puts("No");
	}
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

1
0 0 1 0 2 2
0 0 1 2 2 2
*/