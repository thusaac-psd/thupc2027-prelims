#include<stdio.h>
#include<math.h>
#include<algorithm>
#include<string.h>
#include<assert.h>
#define y1 y1asd
using namespace std;
using ll=long long;
int x1,y1,x2,y2,x3,y3;
ll px[3],py[3];
// inline pair<ld,ld> cal(ld a,ld b,ld c,ld d,ld e,ld f){
// 	//adx+bdy=cd,adx+aey=af
// 	//x=(bf-ce)/(bd-ae)
// 	//y=(cd-af)/(bd-ae)
// 	ld p=b*d-a*e;
// 	return {(b*f-c*e)/p,(c*d-a*f)/p};
// }
bool cal(ll a,ll b,ll c,ll d,ll e,ll f,ll &x,ll &y){
	ll p=b*d-a*e;
	x=b*f-c*e,y=c*d-a*f;
	if(x%p) return 0;
	if(y%p) return 0;
	x/=p,y/=p;
	return 1;
}
bool solve(){
	scanf("%d%d%d%d%d%d",&x1,&y1,&x2,&y2,&x3,&y3);
	ll A=x2-x1,B=y2-y1,C=x3-x1,D=y3-y1;
	bool FL=1;
	for(int i=0;i<3;++i){
		ll X,Y;scanf("%lld%lld",&X,&Y);
		X-=x1,Y-=y1;
		/*
		Ai+Cj=X
		Bi+Dj=Y

		//
		*/
		if(!cal(A,C,X,B,D,Y,px[i],py[i])) FL=0;
		ll d=((px[i]-py[i])%3+3)%3;
		if(d!=i) FL=0;
	}
	if(!FL) return 0;
	for(int i=0;i<3;++i) for(int j=0;j<3;++j){
		if(labs(px[i]-px[j])>1) return 0;
		if(labs(py[i]-py[j])>1) return 0;
	}
	return 1;
}
int main(){
	int T;scanf("%d",&T);
	while(T--) puts(solve()?"Yes":"No");
}