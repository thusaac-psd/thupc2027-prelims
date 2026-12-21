#include<bits/stdc++.h>
#define ci const int
#define D double
using namespace std;
ci N=4e6+5;const D Pi=acos(-1);
struct cpl{
	D x,y;
	cpl(D x=0,D y=0):x(x),y(y){}
	inline cpl operator + (const cpl &t)const{
		return cpl(x+t.x,y+t.y);
	}
	inline cpl operator - (const cpl &t)const{
		return cpl(x-t.x,y-t.y);
	}
	inline cpl operator * (const cpl &t)const{
		return cpl(x*t.x-y*t.y,x*t.y+y*t.x);
	}
}F[N],G[N];
int n,m,R[N];
void FFT(cpl *a,ci n,ci tp){
	for(int i=0;i<n;++i)R[i]=(R[i>>1]>>1)|((i&1)?(n>>1):0);
	for(int i=0;i<n;++i)if(i<R[i])swap(a[i],a[R[i]]);
	for(int len=2;len<=n;len<<=1){
		cpl wn(cos(2*Pi/len*tp),sin(2*Pi/len*tp));
		for(int l=0;l<n;l+=len){
			cpl cur(1,0);
			for(int k=0;k<len>>1;++k){
				cpl al=a[l+k],ar=a[l+k+(len>>1)];
				a[l+k]=al+ar*cur,a[l+k+(len>>1)]=al-ar*cur;
				cur=cur*wn;
			}
		}
	}
}
int main(){
	scanf("%d%d",&n,&m),++n,++m;
	for(int i=0;i<n;++i)scanf("%lf",&F[i].x);
	for(int i=0;i<m;++i)scanf("%lf",&G[i].x);
	int lim=1;
	while(lim<=n+m)lim<<=1;
	FFT(F,lim,1),FFT(G,lim,1);
	for(int i=0;i<lim;++i)F[i]=F[i]*G[i];
	FFT(F,lim,-1);
	for(int i=0;i<n+m-1;++i)printf("%d ",(int)(F[i].x/lim+0.5));
	return 0;
}