#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(!isdigit(ch)){if(ch=='-')f=-1;ch=getchar();}
	while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
struct point{
	int x,y,i;
}p[4],q[4],d[4];
bool veq(point x,point y){
	return (x.x==y.x)&&(x.y==y.y);
}
bool cmp(point x,point y){
	if(x.x!=y.x)return x.x<y.x;
	return x.y<y.y;
}
//¸ßË¹ÏûÔªÀ´×Ô×Ô¼ºÐ´µÄ https://www.luogu.com.cn/record/306077723 
#define eps 1e-14
long double a[5][5];
int gauss(){
	a[1][1]=p[2].x-p[1].x;a[1][2]=p[3].x-p[1].x;a[1][3]=d[1].x;
	a[2][1]=p[2].y-p[1].y;a[2][2]=p[3].y-p[1].y;a[2][3]=d[1].y;
	for(int i=1;i<=2;i++){
		int id=i;
		for(int j=i+1;j<=2;j++)if(abs(a[j][i])>abs(a[id][i]))id=j;
		if(abs(a[id][i])<=eps){
			return -1;
		}
		if(id!=i)for(int j=1;j<=2+1;j++)swap(a[id][j],a[i][j]);
		for(int j=2+1;j>=i;j--)a[i][j]/=a[i][i];
		for(int j=1;j<=2;j++){
			if(j!=i){
				for(int k=2+1;k>=i;k--)a[j][k]-=a[j][i]*a[i][k];
			}
		}
	}
	return 0;
}
void mzn(){
	int t1=p[1].i,t2=p[2].i,t3=p[3].i;
	p[1].i=t2;p[2].i=t3;p[3].i=t1;
}
void mzs(){
	int t1=p[1].i,t2=p[2].i,t3=p[3].i;
	p[1].i=t3;p[2].i=t1;p[3].i=t2;
}
bool check(){
	for(int i=1;i<=3;i++)d[i].x=q[i].x-p[i].x,d[i].y=q[i].y-p[i].y;
	if((!veq(d[1],d[2]))||(!veq(d[2],d[3])))return 0;
	if(gauss()==-1)return 0;
	int k1=round(a[1][3]),k2=round(a[2][3]);
	int l2x=p[2].x-p[1].x,l3x=p[3].x-p[1].x;
	int l2y=p[2].y-p[1].y,l3y=p[3].y-p[1].y;
	if(k1*l2x+k2*l3x!=d[1].x)return 0;
	if(k1*l2y+k2*l3y!=d[1].y)return 0;
	k1%=3;k2%=3;
//	puts("chihaya");
//	cerr<<k1<<" "<<k2<<endl;
	if(k1>0)for(int i=1;i<=k1;i++)mzn();
	else if(k1<0)for(int i=1;i<=-k1;i++)mzs();
	if(k2>0)for(int i=1;i<=k2;i++)mzs();
	else if(k2<0)for(int i=1;i<=-k2;i++)mzn();
//	puts("anon");
//	for(int i=1;i<=3;i++)cerr<<p[i].i<<" "<<q[i].i<<endl;
	for(int i=1;i<=3;i++)if(p[i].i!=q[i].i)return 0;
	return 1;
}
signed main(){
	int t=read();
	while(t--){
		for(int i=1;i<=3;i++)p[i].x=read(),p[i].y=read(),p[i].i=i;
		for(int i=1;i<=3;i++)q[i].x=read(),q[i].y=read(),q[i].i=i;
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