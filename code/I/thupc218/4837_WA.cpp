#include<stdio.h>
#include<math.h>
#include<algorithm>
#include<string.h>
#define y1 y1asd
using namespace std;
using ld=long double;
using ll=long long;
constexpr ld eps=1e-14L;
int x1,y1,x2,y2,x3,y3;
ll px[3],py[3];
/*
x'=ax+by+c
y'=dx+ey+f
*/
ld a[3][4],b[3];
void cal(){
	for(int i=0;i<3;++i){
		for(int j=i;j<3;++j) if(fabsl(a[j][i])>eps){
			if(j!=i) swap(a[j],a[i]);
			break;
		}
		ld c=a[i][i];
		for(int j=i;j<4;++j) a[i][j]/=c;
		for(int j=i+1;j<3;++j){
			ld e=a[j][i];
			for(int k=i;k<4;++k)
				a[j][k]-=a[i][k]*e;
		}
	}
	for(int i=2;~i;--i){
		ld v=a[i][3];
		for(int j=i+1;j<3;++j) v-=b[j]*a[i][j];
		b[i]=v;
	}
}
bool solve(){
	scanf("%d%d%d%d%d%d",&x1,&y1,&x2,&y2,&x3,&y3);
	a[0][0]=x1,a[0][1]=y1,a[0][2]=1,a[0][3]=0;
	a[1][0]=x2,a[1][1]=y2,a[1][2]=1,a[1][3]=1;
	a[2][0]=x3,a[2][1]=y3,a[2][2]=1,a[2][3]=0;
	cal();
	ld A=b[0],B=b[1],C=b[2];
	a[0][0]=x1,a[0][1]=y1,a[0][2]=1,a[0][3]=0;
	a[1][0]=x2,a[1][1]=y2,a[1][2]=1,a[1][3]=0;
	a[2][0]=x3,a[2][1]=y3,a[2][2]=1,a[2][3]=1;
	cal();
	ld D=b[0],E=b[1],F=b[2];
	bool FL=1;
	for(int i=0;i<3;++i){
		ld a,b;scanf("%Lf%Lf",&a,&b);
		ld x=A*a+B*b+C,y=D*a+E*b+F;
		ll X=roundl(x),Y=roundl(y);
		px[i]=X,py[i]=Y;
		if(fabsl(x-X)>eps||fabsl(y-Y)>eps) FL=0;
		int d=((X-Y)%3+3)%3;
		if(d!=i) FL=0;
	}
	for(int i=0;i<3;++i) for(int j=0;j<3;++j){
		if(labs(px[i]-px[j])>1) return 0;
		if(labs(py[i]-py[j])>1) return 0;
	}
	return FL;
}
int main(){
	// freopen("in.txt","r",stdin);
	int T;scanf("%d",&T);
	while(T--) puts(solve()?"Yes":"No");
}